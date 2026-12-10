#include "aes.h"

void mesh_aes_block_encrypt(const uint8_t *key, int key_bits, const uint8_t in[16], uint8_t out[16]) 
{
	AES_ctx_t aes_ctx;
	//AES_init_ctx(&aes_ctx,key,key_bits);
	AES_init_ctx(&aes_ctx,key);
	memcpy(out,in,16);
	AES_ECB_encrypt(&aes_ctx,out);
}
