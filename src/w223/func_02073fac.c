#include <nitro/types.h>

#pragma thumb on

u16 func_020d0c24(void *table, const void *data, u32 len);
BOOL func_02073e8c(u8 *blk, s32 idx, u8 *x);
BOOL func_0207448c(void);

BOOL func_02073fac(u8 *buf) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(u16 *)(buf + 0xfe + i * 0x100) = func_020d0c24(buf + 0x500, buf + i * 0x100, 0xfe);
        while (!func_02073e8c(buf + i * 0x100, i, buf + 0x400)) {
        }
    }
    if (func_0207448c()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
