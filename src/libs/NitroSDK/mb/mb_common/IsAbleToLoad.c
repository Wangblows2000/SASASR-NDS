#include <nitro/types.h>

#pragma thumb on

extern u32 sSegmentType_mb_common[3];
BOOL MBi_IsAbleToRecv(s32 seg, u32 addr, u32 len);

BOOL IsAbleToLoad(s32 seg, u32 addr, u32 len) {
    switch (sSegmentType_mb_common[seg]) {
    case 0:
    case 2:
        return MBi_IsAbleToRecv(seg, addr, len);
    case 1:
        if (addr >= 0x02000000 && addr < 0x023fe800) {
            u32 end = addr + len;
            if (addr < 0x02300000 && end > 0x02300000) {
                return FALSE;
            }
            if (end <= 0x02300000) {
                return TRUE;
            }
            if (end < 0x023fe800 && len <= 0x40000) {
                return TRUE;
            }
            return FALSE;
        }
        if (addr >= 0x037f8000 && addr < 0x0380f000) {
            if (addr + len <= 0x0380f000) {
                return TRUE;
            }
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }
    return FALSE;
}

#pragma thumb reset
