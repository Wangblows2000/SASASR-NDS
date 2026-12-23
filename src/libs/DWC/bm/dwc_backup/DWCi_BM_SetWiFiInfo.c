#include <nitro/types.h>

#pragma thumb on

extern u8 sWiFi_dwc_backup[];
void DWCi_BACKUPlConvWifiInfo(u32 a);
void MATHi_CRC16InitTableRev(void *table, u32 poly);
u16 MATH_CalcCRC16(void *table, const void *data, u32 len);
BOOL DWCi_BACKUPlReadPages(u8 *blk, s32 idx, u32 n);
void OS_Terminate(void);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
BOOL DWCi_BACKUPlWriteAndVerifyPage(u8 *blk, s32 idx, u8 *x);
BOOL writeDisable(void);

BOOL DWCi_BM_SetWiFiInfo(u32 a, u8 *buf) {
    s32 i;
    DWCi_BACKUPlConvWifiInfo(a);
    MATHi_CRC16InitTableRev(buf + 0x200, 0xa001);
    for (i = 0; i < 2; i++) {
        if (!DWCi_BACKUPlReadPages(buf, i, 1)) {
            OS_Terminate();
            return FALSE;
        }
        MI_CpuCopy8(sWiFi_dwc_backup, buf + 0xf0, 0xe);
        *(u16 *)(buf + 0xfe) = MATH_CalcCRC16(buf + 0x200, buf, 0xfe);
        while (!DWCi_BACKUPlWriteAndVerifyPage(buf, i, buf + 0x100)) {
        }
    }
    if (writeDisable()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
