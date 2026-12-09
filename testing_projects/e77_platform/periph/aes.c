#include "aes.h"

// Helper to read a big-endian 32-bit word safely from an unaligned byte array
static inline uint32_t read_be32(const uint8_t *p) 
{
  return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8)  | ((uint32_t)p[3]);
}

// Helper to write a big-endian 32-bit word safely to an unaligned byte array
static inline void write_be32(uint8_t *p, uint32_t v) 
{
  p[0] = (uint8_t)(v >> 24);
  p[1] = (uint8_t)(v >> 16);
  p[2] = (uint8_t)(v >> 8);
  p[3] = (uint8_t)(v);
}

void mesh_aes_block_encrypt(const uint8_t *key, int key_bits, const uint8_t in[16], uint8_t out[16]) 
{
  // 1. Ensure AES peripheral clock is enabled
  if ((RCC->AHB3ENR & RCC_AHB3ENR_AESEN) == 0U) 
  {
    RCC->AHB3ENR |= RCC_AHB3ENR_AESEN;
    (void)RCC->AHB3ENR; // Read-back delay for clock stabilization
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
