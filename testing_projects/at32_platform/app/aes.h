#ifndef _AES_H_
#define _AES_H_

#include "bsp.h"
#include "tiny_aes.h"

#endif

void mesh_aes_block_encrypt(const uint8_t *key, int key_bits, const uint8_t in[16], uint8_t out[16]); 

