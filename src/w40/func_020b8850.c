#include <nitro/types.h>

extern u32 data_02121de8;
extern u32 data_02121e28;
extern u32 data_02121e04;
extern u32 data_02121e48[2];
BOOL func_020b8808(u32 mask, u32 addr);
BOOL func_020b879c(u32 mask, u32 addr, u32 self);

#pragma thumb on

BOOL func_020b8850(void) {
    u32 mask = data_02121de8;

    if (mask == 0 || ((~mask + 1) & ~mask) != 0) {
        return FALSE;
    }
    if (!func_020b8808(mask, data_02121e28)) {
        return FALSE;
    }
    if (data_02121e04 != 0) {
        if (!func_020b8808(data_02121de8, data_02121e04) ||
            (data_02121de8 != 0xffffffff && (data_02121e28 & data_02121de8) != (data_02121e04 & data_02121de8)) ||
            data_02121e28 == data_02121e04) {
            data_02121e04 = 0;
        }
    }
    if (!func_020b879c(data_02121de8, data_02121e48[0], data_02121e28)) {
        data_02121e48[0] = 0;
    }
    if (!func_020b879c(data_02121de8, data_02121e48[1], data_02121e28)) {
        data_02121e48[1] = 0;
    }
    return TRUE;
}

#pragma thumb reset
