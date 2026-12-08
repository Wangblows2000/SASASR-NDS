#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 perm[256];
    u8 rotor;
    u8 ratchet;
    u8 avalanche;
    u8 lastPlain;
    u8 lastCipher;
} UnkCipher_020b1ff8;

void func_020b1fbc(UnkCipher_020b1ff8 *s);
u8 func_020b1f48(const u8 *perm, u32 limit, const u8 *key, u32 keylen, u8 *rsum, u32 *keypos);

void func_020b1ff8(UnkCipher_020b1ff8 *s, const u8 *key, u32 keylen) {
    u32 keypos;
    u8 rsum;
    s32 i;
    u8 j;
    u8 t;
    if (keylen < 1) {
        func_020b1fbc(s);
        return;
    }
    for (i = 0; i < 256; i++) {
        s->perm[i] = i;
    }
    keypos = 0;
    rsum = 0;
    for (i = 255; i >= 0; i--) {
        j = func_020b1f48(s->perm, i, key, keylen, &rsum, &keypos);
        t = s->perm[i];
        s->perm[i] = s->perm[j];
        s->perm[j] = t;
    }
    s->rotor = s->perm[1];
    s->ratchet = s->perm[3];
    s->avalanche = s->perm[5];
    s->lastPlain = s->perm[7];
    s->lastCipher = s->perm[rsum];
    rsum = 0;
}

#pragma thumb reset
