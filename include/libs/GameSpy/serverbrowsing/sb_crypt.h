#ifndef LIBS_GAMESPY_SERVERBROWSING_SB_CRYPT_H
#define LIBS_GAMESPY_SERVERBROWSING_SB_CRYPT_H

#include <nitro/types.h>
#include "base.h"

typedef struct GOACryptState GOACryptState;

struct GOACryptState {
    /* 000 */ u8 cards[256];  /* permutation */
    /* 100 */ u8 rotor;
    /* 101 */ u8 ratchet;
    /* 102 */ u8 avalanche;
    /* 103 */ u8 last_plain;
    /* 104 */ u8 last_cipher;
};

#ifdef __cplusplus
extern "C" {
#endif

u8 keyrand(const u8 *perm, u32 limit, const u8 *key, u32 keylen, u8 *rsum, u32 *keypos);
void GOAHashInit(GOACryptState *s);
void GOACryptInit(GOACryptState *s, const u8 *key, u32 keylen);
u8 GOAByteDecrypt(GOACryptState *s, u8 b);
void GOADecrypt(void *s, u8 *buf, s32 len);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_SERVERBROWSING_SB_CRYPT_H */
