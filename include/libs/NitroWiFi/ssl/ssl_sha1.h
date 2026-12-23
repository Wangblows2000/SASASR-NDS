#ifndef LIBS_NITROWIFI_SSL_SHA1_H
#define LIBS_NITROWIFI_SSL_SHA1_H

#include <nitro/types.h>
#include "base.h"

typedef struct CPSSha1Ctx CPSSha1Ctx;

struct CPSSha1Ctx {
    /* 000 */ u32 state[5];
    /* 014 */ u32 count[2];  /* length in bits, HIGH word first */
    /* 01c */ u8 buffer[0x40];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 padding_sha1[];
extern u8 data_0211395d[];

u32 R_sha1(s32 i, u32 *w);
void char_from_long_sha1(u8 *out, const u32 *in, u32 len);
void long_from_char_sha1(u32 *out, const u8 *in, u32 len);
void CPSi_sha1_block(u32 *h, const u8 *data);
void CPSi_sha1_init(u8 *p0);
void CPSi_sha1_calc(CPSSha1Ctx *c, const u8 *in, u32 len);
void CPSi_sha1_result(CPSSha1Ctx *c, u8 *out);
void CPSi_sha1_result_prng(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SSL_SHA1_H */
