#include <nitro/types.h>

#pragma thumb on

extern char data_021108cc[];
int gpiCheckSocketConnect(void *p, u32 h, s32 *st);
void gpiSetError(void *p, int code, const char *msg);
void gpiCallErrorCallback(void *p, u32 a, s32 type);

int gpiCheckConnect(u8 **p) {
    u8 *o = *p;
    s32 st;
    int r = gpiCheckSocketConnect(p, *(u32 *)(o + 0x1f0), &st);
    if (r != 0)
        return r;
    if (st == 4) {
        gpiSetError(p, 0x107, data_021108cc);
        gpiCallErrorCallback(p, 4, 1);
        return 4;
    }
    if (st == 0)
        return 0;
    *(u32 *)(o + 0x1f4) = 2;
    return 0;
}

#pragma thumb reset
