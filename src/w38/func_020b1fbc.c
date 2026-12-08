#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 perm[256];
    u8 rotor;
    u8 ratchet;
    u8 avalanche;
    u8 lastPlain;
    u8 lastCipher;
} UnkCipher_020b1fbc;

void func_020b1fbc(UnkCipher_020b1fbc *s) {
    s32 i;
    s32 v;
    s->rotor = 1;
    s->ratchet = 3;
    s->avalanche = 5;
    s->lastPlain = 7;
    s->lastCipher = 11;
    v = 255;
    for (i = 0; i < 256; i++) {
        s->perm[i] = v--;
    }
}

#pragma thumb reset
