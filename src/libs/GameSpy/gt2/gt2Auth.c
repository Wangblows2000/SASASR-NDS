#include <nitro/types.h>
#include "libs/GameSpy/gt2/gt2Auth.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/arith.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

BOOL gti2VerifyChallenge(const u8 *p) {
    s32 acc = 0;
    s32 i;
    u8 b0 = p[0];
    for (i = 1; i < 0x20; i++) {
        s32 lt = p[i - 1] < b0 ? 1 : 0;
        s32 big = b0 < 0x4f ? 1 : 0;
        acc = (b0 & 1) ^ (acc ^ ((i ^ p[i - 1]) & 1)) ^ big;
        acc ^= lt;
        if ((acc != 0 && (p[i] & 1) == 0) || (acc == 0 && (p[i] & 1) == 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

u8 *gti2GetChallenge(u8 *p) {
    s32 i;
    s32 acc;
    srand(current_time());
    p[0] = rand() % 0x5d + 0x21;
    acc = 0;
    for (i = 1; i < 0x20; i++) {
        s32 lt = p[i - 1] < p[0] ? 1 : 0;
        s32 big = p[0] < 0x4f ? 1 : 0;
        acc = (p[0] & 1) ^ (acc ^ ((i ^ p[i - 1]) & 1)) ^ big;
        acc ^= lt;
        p[i] = rand() % 0x5d + 0x21;
        if ((acc != 0 && (p[i] & 1) == 0) || (acc == 0 && (p[i] & 1) == 1)) {
            p[i]++;
        }
    }
    return p;
}

/* Both branches store the character themselves; the compiler merges the tails. */
u8 *gti2GetResponse(u8 *out, const u8 *key) {
    s32 i;
    s32 c;
    s32 r;
    BOOL ok;
    s32 len;

    len = strlen(data_021116f4);
    ok = gti2VerifyChallenge(key);
    for (i = 0; i < 0x20; i++) {
        if (!ok || i == 0 || i == 0xd) {
            out[i] = rand() % 0x5d + 0x21;
        } else {
            if (i == 1 || i == 0xe) {
                c = ((s8 *)key)[i];
            } else {
                c = ((s8 *)key)[i - 1];
            }
            r = (data_021116f4[(i + key[i]) % len] + key[i] * i) % 32;
            out[i] = abs(data_021116f4[(0x4647 * i * c) % len] ^ key[r]) % 0x5d + 0x21;
        }
    }
    return out;
}

BOOL gti2CheckResponse(const u8 *a, const u8 *b) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (i != 0 && i != 0xd && a[i] != b[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset

