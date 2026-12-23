#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 perm[256];
    u8 rotor;
    u8 ratchet;
    u8 avalanche;
    u8 lastPlain;
    u8 lastCipher;
} UnkCipher_020b2074;

u8 GOAByteDecrypt(UnkCipher_020b2074 *s, u8 b) {
    u8 t;
    s->ratchet += s->perm[s->rotor++];
    t = s->perm[s->lastCipher];
    s->perm[s->lastCipher] = s->perm[s->ratchet];
    s->perm[s->ratchet] = s->perm[s->lastPlain];
    s->perm[s->lastPlain] = s->perm[s->rotor];
    s->perm[s->rotor] = t;
    s->avalanche += s->perm[t];
    s->lastPlain = b ^ s->perm[(u8)(s->perm[s->avalanche] + s->perm[s->rotor])]
                     ^ s->perm[s->perm[(u8)(s->perm[s->lastPlain] + s->perm[s->lastCipher] + s->perm[s->ratchet])]];
    s->lastCipher = b;
    return s->lastPlain;
}

#pragma thumb reset
