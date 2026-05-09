#ifndef STRUMOK_H
#define STRUMOK_H

#include <stdint.h>
#include <string.h>

#define STRUMOK_EXPORTS


typedef struct Dstu8845Ctx_st {
	uint64_t  S[16];
	uint64_t  r[2];
	uint64_t  key[8];
	uint64_t  iv[4];
	uint8_t   key_size; // Key size in bytes
}*PDstu8845Ctx_st;

//typedef struct Dstu8845Ctx_st_app {
//	PDstu8845Ctx_st st;
//	uint64_t  rest64[16];
//	uint64_t	count;
//}*PDstu8845Ctx_st_app;

#define Dstu8845Ctx	Dstu8845Ctx_st

#define swap64(y,x){	\
	uint8_t *pt = (uint8_t*)&y, swap64_t;	\
	y = x;		\
	swap64_t = pt[0]; pt[0] = pt[7]; pt [7]=swap64_t;	\
	swap64_t = pt[1]; pt[1] = pt[6]; pt [6]=swap64_t;	\
	swap64_t = pt[2]; pt[2] = pt[5]; pt [5]=swap64_t;	\
	swap64_t = pt[3]; pt[3] = pt[4]; pt [4]=swap64_t;	\
}

#ifdef  __cplusplus
extern "C" {
#endif



PDstu8845Ctx_st dstu8845_alloc();


int dstu8845_init(PDstu8845Ctx_st ctx, const uint64_t *key, uint8_t key_size, const uint64_t *iv);

int dstu8845_set_iv(PDstu8845Ctx_st ctx, const uint64_t *iv);

int dstu8845_crypt(PDstu8845Ctx_st ctx, const uint8_t *in, size_t inl, uint8_t *out);

void dstu8845_stream_blocks(PDstu8845Ctx_st ctx, uint8_t* out_stream8, uint32_t blocks);

void dstu8845_free(PDstu8845Ctx_st ctx);


#ifdef  __cplusplus
}
#endif

#endif

