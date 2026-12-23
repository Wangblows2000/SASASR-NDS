#include <nitro/types.h>

#pragma thumb on

extern u32 sSegmentType_mb_common[3];

BOOL MBi_IsAbleToRecv(s32 seg, u32 addr, u32 len) {
    switch (sSegmentType_mb_common[seg]) {
    case 2:
        if (addr >= 0x027ffe00 && addr + len <= 0x027fff60) {
            return TRUE;
        }
        break;
    case 0:
        if (addr >= 0x02000000 && addr + len <= 0x022c0000) {
            return TRUE;
        }
        break;
    case 1:
        if (addr >= 0x022c0000 && addr + len <= 0x02300000) {
            return TRUE;
        }
        if (addr >= 0x02000000 && addr + len <= 0x02300000) {
            return TRUE;
        }
        break;
    default:
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
