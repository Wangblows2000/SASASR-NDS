#include <nitro/types.h>

#pragma thumb on

void func_020b1064(void *a, void *b, s32 idx, s32 c, s32 d);

void func_020b1204(void *a, void *b, s32 c0, s32 d0, s32 c1, s32 d1, s32 c2, s32 d2) {
    func_020b1064(a, b, 0, c0, d0);
    func_020b1064(a, b, 1, c1, d1);
    func_020b1064(a, b, 2, c2, d2);
}

#pragma thumb reset
