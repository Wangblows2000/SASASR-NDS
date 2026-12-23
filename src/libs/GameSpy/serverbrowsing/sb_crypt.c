#include <nitro/types.h>
#include "libs/GameSpy/serverbrowsing/sb_crypt.h"

#pragma thumb on

u8 keyrand(const u8 *perm, u32 limit, const u8 *key, u32 keylen, u8 *rsum, u32 *keypos) {
    u32 mask;
    u32 u;
    u32 retry;
    if (limit == 0) {
        return 0;
    }
    retry = 0;
    mask = 1;
    while (mask < limit) {
        mask = (mask << 1) + 1;
    }
    do {
        *rsum = perm[*rsum] + key[(*keypos)++];
        if (*keypos >= keylen) {
            *keypos = 0;
            *rsum += keylen;
        }
        u = mask & *rsum;
        if (++retry > 11) {
            u %= limit;
        }
    } while (u > limit);
    return u;
}

void GOAHashInit(GOACryptState *s) {
    s32 i;
    s32 v;
    s->rotor = 1;
    s->ratchet = 3;
    s->avalanche = 5;
    s->last_plain = 7;
    s->last_cipher = 11;
    v = 255;
    for (i = 0; i < 256; i++) {
        s->cards[i] = v--;
    }
}

void GOACryptInit(GOACryptState *s, const u8 *key, u32 keylen) {
    u32 keypos;
    u8 rsum;
    s32 i;
    u8 j;
    u8 t;
    if (keylen < 1) {
        GOAHashInit(s);
        return;
    }
    for (i = 0; i < 256; i++) {
        s->cards[i] = i;
    }
    keypos = 0;
    rsum = 0;
    for (i = 255; i >= 0; i--) {
        j = keyrand(s->cards, i, key, keylen, &rsum, &keypos);
        t = s->cards[i];
        s->cards[i] = s->cards[j];
        s->cards[j] = t;
    }
    s->rotor = s->cards[1];
    s->ratchet = s->cards[3];
    s->avalanche = s->cards[5];
    s->last_plain = s->cards[7];
    s->last_cipher = s->cards[rsum];
    rsum = 0;
}

u8 GOAByteDecrypt(GOACryptState *s, u8 b) {
    u8 t;
    s->ratchet += s->cards[s->rotor++];
    t = s->cards[s->last_cipher];
    s->cards[s->last_cipher] = s->cards[s->ratchet];
    s->cards[s->ratchet] = s->cards[s->last_plain];
    s->cards[s->last_plain] = s->cards[s->rotor];
    s->cards[s->rotor] = t;
    s->avalanche += s->cards[t];
    s->last_plain = b ^ s->cards[(u8)(s->cards[s->avalanche] + s->cards[s->rotor])]
                     ^ s->cards[s->cards[(u8)(s->cards[s->last_plain] + s->cards[s->last_cipher] + s->cards[s->ratchet])]];
    s->last_cipher = b;
    return s->last_plain;
}

void GOADecrypt(void *s, u8 *buf, s32 len) {
    s32 i;
    for (i = 0; i < len; i++) {
        buf[i] = GOAByteDecrypt(s, buf[i]);
    }
}

#pragma thumb reset

