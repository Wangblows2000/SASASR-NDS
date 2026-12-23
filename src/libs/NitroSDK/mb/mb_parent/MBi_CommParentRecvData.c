#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

extern u32 sNextBlockFlags_mb_parent;
u16 *WM_ReadMPData(void *arg, u32 idx);
void MBi_CommParentRecvDataPerChild(u16 *p, u32 idx);

void MBi_CommParentRecvData(void *arg) {
    u16 i;
    for (i = 0; i < 16; i++) {
        if (*(gMBParentWork + i * 0x5d4 + 0x1d52)) {
            *(u16 *)(gMBParentWork + i * 0x5d4 + 0x1d4a) = 0;
        }
    }
    sNextBlockFlags_mb_parent = 0;
    for (i = 1; i <= 15; i++) {
        u16 *p = WM_ReadMPData(arg, i);
        if (p != NULL && *p != 0xffff && *p != 0) {
            MBi_CommParentRecvDataPerChild(p, i);
        }
    }
}

#pragma thumb reset
