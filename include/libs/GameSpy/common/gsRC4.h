#ifndef LIBS_GAMESPY_COMMON_GSRC4_H
#define LIBS_GAMESPY_COMMON_GSRC4_H

#include <nitro/types.h>
#include "base.h"

typedef struct RC4Context RC4Context;

struct RC4Context {
    /* 000 */ u8 x;
    /* 001 */ u8 y;
    /* 002 */ u8 state[256];
};

#ifdef __cplusplus
extern "C" {
#endif

void swap_byte(u8 *p0, u8 *p1);
void RC4Init(RC4Context *st, const u8 *key, s32 keyLen);
void RC4Encrypt(RC4Context *st, const u8 *in, u8 *out, s32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_GSRC4_H */
