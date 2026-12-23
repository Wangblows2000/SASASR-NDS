#ifndef LIBS_NITROWIFI_SSL_RCA4_H
#define LIBS_NITROWIFI_SSL_RCA4_H

#include <nitro/types.h>
#include "base.h"

typedef struct CPSRc4Ctx CPSRc4Ctx;

struct CPSRc4Ctx {
    /* 000 */ u8 i;
    /* 001 */ u8 j;
    /* 002 */ u8 s[0x100];
};

#ifdef __cplusplus
extern "C" {
#endif

void CPSi_rc4_init(CPSRc4Ctx *c, const u8 *key, s32 keylen);
void CPSi_rc4_crypt(CPSRc4Ctx *c, u8 *data, s32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_SSL_RCA4_H */
