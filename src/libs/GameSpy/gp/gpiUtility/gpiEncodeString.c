#include <nitro/types.h>

#pragma thumb on

u32 strlen(const char *s);
void Util_RandSeed(u32 seed);
s32 Util_RandInt(s32 lo, s32 hi);
void B64Encode(const char *in, char *out, s32 len, s32 mode);

void gpiEncodeString(const char *s, char *out) {
    char buf[0x20];
    u32 i;
    u32 len = strlen(s);
    Util_RandSeed(0x79707367);
    for (i = 0; i < len; i++) {
        char k = Util_RandInt(0, 0xff);
        buf[i] = s[i] ^ k;
    }
    buf[i] = 0;
    B64Encode(buf, out, len, 1);
}

#pragma thumb reset
