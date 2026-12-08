#include <nitro/types.h>

#pragma thumb on

extern char data_021108cc[];
int func_020abcf4(void *p, u32 h, s32 *st);
void func_020abe6c(void *p, int code, const char *msg);
void func_020a5dac(void *p, u32 a, s32 type);

int func_020a6ea8(u8 **p) {
    u8 *o = *p;
    s32 st;
    int r = func_020abcf4(p, *(u32 *)(o + 0x1f0), &st);
    if (r != 0)
        return r;
    if (st == 4) {
        func_020abe6c(p, 0x107, data_021108cc);
        func_020a5dac(p, 4, 1);
        return 4;
    }
    if (st == 0)
        return 0;
    *(u32 *)(o + 0x1f4) = 2;
    return 0;
}

#pragma thumb reset
