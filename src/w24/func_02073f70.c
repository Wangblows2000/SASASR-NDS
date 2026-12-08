#include <nitro/types.h>

#pragma thumb on

BOOL func_02073e8c(u8 *blk, s32 idx, u32 x);
BOOL func_0207448c(void);

BOOL func_02073f70(u8 *buf, u32 *flags, u32 x) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            while (!func_02073e8c(buf + i * 0x100, i, x)) {
            }
        }
    }
    if (func_0207448c()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
