#include <nitro/types.h>

#pragma thumb on

s32 func_020b5108(void);
s32 func_020b50c0(s32 p0, s32 p1, s32 p2);

s32 func_020b50a8(s32 p0, s32 p1, s32 p2) {
    if (p0 == 0 || p1 == 0) {
        return func_020b5108();
    }
    return func_020b50c0(p0, p1, p2);
}

#pragma thumb reset
