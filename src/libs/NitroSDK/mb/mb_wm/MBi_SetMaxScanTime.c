/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScanParam_mb_wm[];

void MBi_SetMaxScanTime(s32 p0) {
    *(u16 *)((u8 *)sScanParam_mb_wm + 0x8) = p0;
}

#pragma thumb reset
