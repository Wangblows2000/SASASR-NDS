#include <nitro/types.h>

#pragma thumb on

BOOL DWCi_BACKUPlWriteAndVerifyPage(u8 *blk, s32 idx, u32 x);
BOOL writeDisable(void);

BOOL DWCi_BACKUPlWritePage(u8 *buf, u32 *flags, u32 x) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            while (!DWCi_BACKUPlWriteAndVerifyPage(buf + i * 0x100, i, x)) {
            }
        }
    }
    if (writeDisable()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
