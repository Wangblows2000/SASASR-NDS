#include <nitro/types.h>

#pragma thumb on

u32 func_020e378c(const char *s);
void func_0209c228(u32 seed);
s32 func_0209c244(s32 lo, s32 hi);
void func_0209c44c(const char *in, char *out, s32 len, s32 mode);

void func_020abe98(const char *s, char *out) {
    char buf[0x20];
    u32 i;
    u32 len = func_020e378c(s);
    func_0209c228(0x79707367);
    for (i = 0; i < len; i++) {
        char k = func_0209c244(0, 0xff);
        buf[i] = s[i] ^ k;
    }
    buf[i] = 0;
    func_0209c44c(buf, out, len, 1);
}

#pragma thumb reset
