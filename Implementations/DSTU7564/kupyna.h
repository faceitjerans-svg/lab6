//#ifdef _KUPYNA
#ifndef __KUPYNA_H__
#define __KUPYNA_H__


#include <limits.h>
#ifdef __linux__
#include <stdint.h>
#include <stddef.h>
#endif

#if (ULLONG_MAX != 0xFFFFFFFFFFFFFFFFULL)
#error "Architecture not supported. Required type `unsigned long long` to fit 64 bits."
#endif

#define BITS_IN_WORD 64

#if (CHAR_BIT != 8)
#error "Architecture not supported. Required type `char` to fit 8 bits."
#endif

#define BITS_IN_BYTE 8
#define ROWS 8
#define NB_512 8
#define NB_1024 16
#define NR_512 10
#define NR_1024 14
#define STATE_BYTE_SIZE_512 (NB_512 * ROWS)
#define STATE_BYTE_SIZE_1024 (NB_1024 * ROWS)
#define LENGTH_RECORD_NBYTES (96 / 8)

#ifndef __linux__
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;
#endif

typedef struct {
    uint64_t state[NB_1024];  ///< Hash function internal state (of maximum possible size to fit for all modes of operation).
    size_t nbytes;  ///< Number of bytes currently located in state.
    size_t data_nbytes;  ///< Number of bytes in input data sequence.
    uint8_t padding[STATE_BYTE_SIZE_1024 * 2];  ///< Space for extra bytes and padding.
    size_t pad_nbytes;  ///< Number of bytes currently located in padding buffer.
    size_t hash_nbits;  ///< Hash code bit length.
} kupyna_t;


#if defined(__cplusplus)
extern "C" {
#endif
	//extern	uint64_t kupyna_table[][256];
/*!
 * Initialize Kupyna hash function context.
 * Choose appropriate state size.
 * @param hash_hbits Bit size of the hash code to generate.
 * @param ctx Context of the Kupyna hash function.
 * @return Non-zero value in case of error, 0 in case of success.
 */
int KupynaInit(size_t hash_nbits, kupyna_t* ctx);


/*!
 * Generate hash code for input message of given bit length.
 * @param ctx Context of the Kupyna hash function.
 * @param data Pointer to input message bytes array to be digested.
 * @param msg_nbits Input message bit size.
 * @param hash_code Pointer to memory, allocated for storing generated hash
 * code.
 * It is user's responsibility to allocate enough memory for the hash code.
 * @return value
 */
void KupynaHash512(kupyna_t* ctx, uint8_t* data, size_t msg_nbits, uint8_t* hash_code);
void KupynaHash1024(kupyna_t* ctx, uint8_t* data, size_t msg_nbits, uint8_t* hash_code);

void Kupyna256(uint8_t*src, size_t nbytes, uint8_t*dest);
void Kupyna512(uint8_t*src, size_t nbytes, uint8_t*dest);


#if defined(__cplusplus)
}
#endif

#endif  /* __KUPYNA_H__ */
//#endif
