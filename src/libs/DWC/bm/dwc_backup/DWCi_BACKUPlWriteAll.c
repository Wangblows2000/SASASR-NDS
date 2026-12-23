#include <nitro/types.h>

#pragma thumb on

u16 MATH_CalcCRC16(void *table, const void *data, u32 len);
BOOL DWCi_BACKUPlWriteAndVerifyPage(u8 *blk, s32 idx, u8 *x);
BOOL writeDisable(void);

BOOL DWCi_BACKUPlWriteAll(u8 *buf) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(u16 *)(buf + 0xfe + i * 0x100) = MATH_CalcCRC16(buf + 0x500, buf + i * 0x100, 0xfe);
        while (!DWCi_BACKUPlWriteAndVerifyPage(buf + i * 0x100, i, buf + 0x400)) {
        }
    }
    if (writeDisable()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
