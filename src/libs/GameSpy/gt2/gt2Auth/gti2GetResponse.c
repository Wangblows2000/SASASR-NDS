#include <nitro/types.h>

#pragma thumb on

extern char data_021116f4[];

u32 strlen(const char *s);
BOOL gti2VerifyChallenge(const u8 *p);
s32 rand(void);
s32 abs(s32 c);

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

#pragma thumb reset
