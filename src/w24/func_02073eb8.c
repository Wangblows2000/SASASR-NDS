#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd0c[];
void func_020744f0(u32 a);
void func_020d0b5c(void *table, u32 poly);
u16 func_020d0c24(void *table, const void *data, u32 len);
BOOL func_02073e70(u8 *blk, s32 idx, u32 n);
void func_020d86f4(void);
void func_020d5208(const void *src, void *dst, u32 n);
BOOL func_02073e8c(u8 *blk, s32 idx, u8 *x);
BOOL func_0207448c(void);

BOOL func_02073eb8(u32 a, u8 *buf) {
    s32 i;
    func_020744f0(a);
    func_020d0b5c(buf + 0x200, 0xa001);
    for (i = 0; i < 2; i++) {
        if (!func_02073e70(buf, i, 1)) {
            func_020d86f4();
            return FALSE;
        }
        func_020d5208(data_0211dd0c, buf + 0xf0, 0xe);
        *(u16 *)(buf + 0xfe) = func_020d0c24(buf + 0x200, buf, 0xfe);
        while (!func_02073e8c(buf, i, buf + 0x100)) {
        }
    }
    if (func_0207448c()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
