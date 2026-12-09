#include "stm32l4xx.h"
#include <stdint.h>

/**
 * @brief  Encrypts or decrypts a single 16-byte block using AES-128 ECB.
 * @param  key:     Pointer to 4 x 32-bit key words (key[0] = LSB [31:0], key[3] = MSB [127:96])
 * @param  input:   Pointer to 4 x 32-bit input words (input[0] = MSB [127:96], input[3] = LSB [31:0])
 * @param  output:  Pointer to 4 x 32-bit output buffer
 * @param  decrypt: 0 for Encryption, 1 for Decryption
 */
void AES128_ECB_ProcessBlock(const uint32_t key[4], const uint32_t input[4], uint32_t output[4], uint8_t decrypt) {
    // 1. Enable AES peripheral clock on AHB2
    RCC->AHB2ENR |= RCC_AHB2ENR_AESEN;
    (void)RCC->AHB2ENR; // Read-back delay for clock stabilization

    // 2. Ensure AES is disabled before configuration
    AES->CR &= ~AES_CR_EN;

    // 3. Configure: 128-bit key (KEYSIZE=0), ECB mode (CHMOD=00), no byte swapping (DATATYPE=00)
    AES->CR = 0;

    if (decrypt) {
        // For ECB/CBC decryption, we first derive the decryption key (Mode 2: 0b01)
        AES->CR |= (1U << AES_CR_MODE_Pos);

        // Load original encryption key (LSB first)
        AES->KEYR0 = key[0];
        AES->KEYR1 = key[1];
        AES->KEYR2 = key[2];
        AES->KEYR3 = key[3];

        // Enable AES to start key derivation
        AES->CR |= AES_CR_EN;

        // Wait for Computation Complete Flag (CCF)
        while ((AES->SR & AES_SR_CCF) == 0) {}

        // Clear CCF flag (AES automatically disables EN upon completing Mode 2)
        AES->CR |= AES_CR_CCFC;

        // Set Mode 3: Decryption (0b10). KEYRx now holds the derived key automatically.
        AES->CR = (2U << AES_CR_MODE_Pos);
    } else {
        // Set Mode 1: Encryption (0b00)
        AES->CR = (0U << AES_CR_MODE_Pos);

        // Load encryption key (LSB first)
        AES->KEYR0 = key[0];
        AES->KEYR1 = key[1];
        AES->KEYR2 = key[2];
        AES->KEYR3 = key[3];
    }

    // 4. Enable AES peripheral for data processing
    AES->CR |= AES_CR_EN;

    // 5. Write 128-bit input block (MSB first)
    AES->DINR = input[0];
    AES->DINR = input[1];
    AES->DINR = input[2];
    AES->DINR = input[3];

    // 6. Wait for computation to complete
    while ((AES->SR & AES_SR_CCF) == 0) {}

    // 7. Read 128-bit output block (MSB first)
    output[0] = AES->DOUTR;
    output[1] = AES->DOUTR;
    output[2] = AES->DOUTR;
    output[3] = AES->DOUTR;

    // 8. Clear CCF flag and disable AES
    AES->CR |= AES_CR_CCFC;
    AES->CR &= ~AES_CR_EN;
}

int main(void) {
    // NIST Key: 2b7e1516 28aed2a6 abf71588 09cf4f3c
    // Stored LSB word first in KEYR0..KEYR3:
    const uint32_t aes_key[4] = {
        0x09cf4f3c, // KEYR0 [31:0]
        0xabf71588, // KEYR1 [63:32]
        0x28aed2a6, // KEYR2 [95:64]
        0x2b7e1516  // KEYR3 [127:96]
    };

    // NIST Plaintext: 3243f6a8 885a308d 313198a2 e0370734
    // Fed MSB word first into DINR:
    const uint32_t plaintext[4] = {
        0x3243f6a8, // [127:96]
        0x885a308d, // [95:64]
        0x313198a2, // [63:32]
        0xe0370734  // [31:0]
    };

    uint32_t ciphertext[4] = {0};
    uint32_t decrypted[4]  = {0};

    // Expected Ciphertext: 3925841d 02dc09fb dc118597 196a0b32
    AES128_ECB_ProcessBlock(aes_key, plaintext, ciphertext, 0);

    // Expected Decrypted: Matches plaintext
    AES128_ECB_ProcessBlock(aes_key, ciphertext, decrypted, 1);

    while (1) {}
}


////////////////////////////////////////


#include "stm32l4xx.h"
#include <stdint.h>

// Helper to read a big-endian 32-bit word safely from an unaligned byte array
static inline uint32_t read_be32(const uint8_t *p) 
{
  return ((uint32_t)p[0] << 24) | (uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8)  | ((uint32_t)p[3]);
}

// Helper to write a big-endian 32-bit word safely to an unaligned byte array
static inline void write_be32(uint8_t *p, uint32_t v) 
{
  p[0] = (uint8_t)(v >> 24);
  p[1] = (uint8_t)(v >> 16);
  p[2] = (uint8_t)(v >> 8);
  p[3] = (uint8_t)(v);
}

#ifdef __cplusplus
extern "C" {
#endif

void mesh_aes_block_encrypt(const uint8_t *key, int key_bits, const uint8_t in[16], uint8_t out[16]) 
{
  // 1. Ensure AES peripheral clock is enabled
  if ((RCC->AHB2ENR & RCC_AHB2ENR_AESEN) == 0U) 
  {
    RCC->AHB2ENR |= RCC_AHB2ENR_AESEN;
    (void)RCC->AHB2ENR; // Read-back delay for clock stabilization
  }
  // 2. Disable AES peripheral before modifying configuration or keys
  AES->CR &= ~AES_CR_EN;
  // 3. Configure CR:
  //    - MODE = 00 (Mode 1: Encryption)
  //    - CHMOD = 00 (ECB mode - meshy handles CTR counter/XOR externally)
  //    - DATATYPE = 00 (No swapping, since we pack words explicitly in big-endian)
  //    - KEYSIZE = 1 for 256-bit, 0 for 128-bit
  uint32_t cr = 0U;
  if (key_bits == 256) cr |= AES_CR_KEYSIZE;
  AES->CR = cr;
  // 4. Load the key (KEYR0 holds the Least Significant 32-bit word)
  if (key_bits == 256) 
  {
    AES->KEYR7 = read_be32(key + 0);
    AES->KEYR6 = read_be32(key + 4);
    AES->KEYR5 = read_be32(key + 8);
    AES->KEYR4 = read_be32(key + 12);
    AES->KEYR3 = read_be32(key + 16);
    AES->KEYR2 = read_be32(key + 20);
    AES->KEYR1 = read_be32(key + 24);
    AES->KEYR0 = read_be32(key + 28);
  } 
  else 
  {
    AES->KEYR3 = read_be32(key + 0);
    AES->KEYR2 = read_be32(key + 4);
    AES->KEYR1 = read_be32(key + 8);
    AES->KEYR0 = read_be32(key + 12);
  }
  // 5. Enable AES peripheral
  AES->CR |= AES_CR_EN;
  // 6. Write 128-bit input block (DINR expects Most Significant 32-bit word first)
  AES->DINR = read_be32(in + 0);
  AES->DINR = read_be32(in + 4);
  AES->DINR = read_be32(in + 8);
  AES->DINR = read_be32(in + 12);
  // 7. Wait for Computation Complete Flag (CCF)
  while ((AES->SR & AES_SR_CCF) == 0U) {}
  // 8. Read 128-bit encrypted output block (MSB word first)
  write_be32(out + 0,  AES->DOUTR);
  write_be32(out + 4,  AES->DOUTR);
  write_be32(out + 8,  AES->DOUTR);
  write_be32(out + 12, AES->DOUTR);
  // 9. Clear CCF flag and disable AES
  AES->CR |= AES_CR_CCFC;
  AES->CR &= ~AES_CR_EN;
}
#ifdef __cplusplus
}
#endif

