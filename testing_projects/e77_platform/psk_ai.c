#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

/**
 * Decodes a Base64 (or URL-safe Base64) string into a binary AES key buffer.
 *
 * @param b64_in      Null-terminated Base64 string (e.g., 24 chars for AES-128, 44 chars for AES-256)
 * @param key_out     Output buffer for the binary key (recommend uint8_t key[32])
 * @param max_out_len Size of key_out in bytes (e.g., 32)
 * @param out_len     Pointer to store actual decoded key length (16 for AES-128, 32 for AES-256)
 * @return            true on success, false on invalid character or buffer overflow
 */
bool base64_to_aes_key(const char *b64_in, uint8_t *key_out, size_t max_out_len, size_t *out_len) 
{
  if (!b64_in || !key_out || !out_len) return false;
  // Lookup table for ASCII 0-127 (-1 = invalid, -2 = padding '=')
  static const int8_t b64_table[128] = 
  {
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
    -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,62,-1,63, // '+' (43), '-' (45), '/' (47)
    52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-2,-1,-1, // '0'-'9', '=' (61)
    -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14, // 'A'-'O'
    15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,63, // 'P'-'Z', '_' (95)
    -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40, // 'a'-'o'
    41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1  // 'p'-'z'
  };

  uint32_t accumulator = 0;
  int bits_collected = 0;
  size_t written = 0;
  bool padding_seen = false;

  for (size_t i = 0; b64_in[i] != '\0'; i++) 
  {
    uint8_t c = (uint8_t)b64_in[i];
    // Skip optional whitespace/newlines
    if (c == ' ' || c == '\r' || c == '\n' || c == '\t') continue;
    if (c >= 128) return false;
    int8_t val = b64_table[c];
    if (val == -1) return false; // Invalid Base64 character
    if (val == -2) // '=' padding
    { 
      padding_seen = true;
      continue;
    }
    if (padding_seen) return false; // Data characters cannot appear after '='
    accumulator = (accumulator << 6) | (uint32_t)val;
    bits_collected += 6;
    if (bits_collected >= 8) 
    {
      bits_collected -= 8;
      if (written >= max_out_len) return false; // Output buffer too small
      key_out[written++] = (uint8_t)((accumulator >> bits_collected) & 0xFF);
    }
  }
  *out_len = written;
  return true;
}

int main(void) 
{
  // Example 32-byte (256-bit) Meshtastic PSK in Base64
  const char *psk_b64 = "1PG7OiApB1nwvP+rz05pAQ=="; // 16-byte example (AES-128)
  uint8_t aes_key[32];
  size_t key_len = 0;

  if (base64_to_aes_key(psk_b64, aes_key, sizeof(aes_key), &key_len)) 
  {
    // Validate standard AES key sizes (16 bytes = AES-128, 32 bytes = AES-256)
    if (key_len == 16 || key_len == 32) 
    {
      printf("Decoded %zu-byte AES-%zu key: ", key_len, key_len * 8);
      for (size_t i = 0; i < key_len; i++) printf("%02X", aes_key[i]);
      printf("\n");
    } 
    else printf("Warning: Key length is %zu bytes (not standard AES-128/256)\n", key_len);
  } 
  else printf("Failed to decode Base64 PSK.\n");
  return 0;
}

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

/**
 * Expands a decoded Meshtastic PSK according to firmware rules:
 *  - 0 bytes or 1 byte == 0x00 -> No encryption (out_len = 0)
 *  - 1 byte (0x01..0xFF)       -> Expands to 16-byte AES-128 default key variant
 *  - 16 or 32 bytes            -> Kept as-is (AES-128 / AES-256)
 *
 * @param key_buf  Buffer containing decoded PSK (must be at least 32 bytes capacity)
 * @param key_len  Pointer to current decoded length; updated to expanded length (0, 16, or 32)
 * @return         true if valid key length, false if invalid length (e.g., 2..15 bytes)
 */
bool meshtastic_expand_psk(uint8_t *key_buf, size_t *key_len) 
{
  if (!key_buf || !key_len) return false;
  static const uint8_t default_psk[16] = 
  {
    0xd4, 0xf1, 0xbb, 0x3a, 0x20, 0x29, 0x07, 0x59,
    0xf0, 0xbc, 0xff, 0xab, 0xcf, 0x4e, 0x69, 0x01
  };
  if (*key_len == 0) return true; // No encryption
  if (*key_len == 1) 
  {
    uint8_t shorthand = key_buf[0];
    if (shorthand == 0x00) 
    {
      *key_len = 0; // 0x00 disables encryption
      return true;
    }
    memcpy(key_buf, default_psk, sizeof(default_psk));
    key_buf[15] = (uint8_t)(key_buf[15] + (shorthand - 1));
    *key_len = 16;
    return true;
  }
  // Standard AES-128 (16 bytes) or AES-256 (32 bytes)
  if (*key_len == 16 || *key_len == 32) return true;
  return false; // Invalid PSK length
}

