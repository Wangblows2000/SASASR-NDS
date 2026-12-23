#ifndef LIBS_NITROWIFI_SSL_MD5_H
#define LIBS_NITROWIFI_SSL_MD5_H

#include <nitro/types.h>
#include "base.h"

typedef struct CPSMd5Ctx CPSMd5Ctx;

struct CPSMd5Ctx {
    /* 000 */ u32 state[4];
    /* 010 */ u32 count[2];  /* length in bits, low word first */
    /* 018 */ u8 buffer[0x40];
};

#ifdef __cplusplus
extern "C" {
#endif

extern const u8 itab[];
extern u8 padding_md5[];
extern const u32 ktab[];

void char_from_long_md5(s32 p0, s32 p1, s32 p2);
void long_from_char_md5(s32 p0, s32 p1, s32 p2);
void CPSi_md5_block(u32 *st, const u8 *data);
void CPSi_md5_init(u8 *p0);
void CPSi_md5_calc(CPSMd5Ctx *c, const u8 *in, u32 len);
void CPSi_md5_result(CPSMd5Ctx *c, u8 *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SSL_MD5_H */
