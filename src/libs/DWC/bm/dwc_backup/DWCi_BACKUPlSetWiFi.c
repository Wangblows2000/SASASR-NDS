/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWiFi_dwc_backup[];
s32 MI_CpuCopy8();

void DWCi_BACKUPlSetWiFi(s32 p0) {
    MI_CpuCopy8(p0, sWiFi_dwc_backup, 0xe);
}

#pragma thumb reset
