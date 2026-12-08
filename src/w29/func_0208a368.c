#include <nitro/types.h>

#pragma thumb on

s32 func_0208c854(u32 h);
void func_0208ca1c(u32 h, s32 a, s32 *y, s32 *x);
void func_0208c858(u32 h, s32 i, s32 v, s32 w);

void func_0208a368(u32 h, s32 lim) {
    s32 y;
    s32 x;
    s32 n = func_0208c854(h);
    s32 i;
    s32 v;
    for (i = 0; i < n; i++) {
        func_0208ca1c(h, i, &y, &x);
        if (x >= lim && x < 0xc0) {
            v = 0;
        } else {
            v = 0x200;
        }
        func_0208c858(h, i, v, 0);
    }
}

#pragma thumb reset
