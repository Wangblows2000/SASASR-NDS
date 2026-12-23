#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern void MB_EndToIdle(void);

BOOL DWCi_MOV_ParentRequestEnd(void) {
    u8 st = sWork_mov_parent->fa90;
    if (st == 1 || st == 0x14 || st == 0x17 || st == 0x1a || st == 0x1d) {
        sWork_mov_parent->fa90 = 0x22;
        sWork_mov_parent->faac = 0;
        return TRUE;
    }
    if (st == 4 || st == 5 || st == 6 || st == 0xd) {
        if (st == 4 && sWork_mov_parent->fa98 < 6) {
            return FALSE;
        }
        MB_EndToIdle();
        sWork_mov_parent->fa90 = 0x10;
        sWork_mov_parent->faac = 2;
        return TRUE;
    }
    if (st == 9 || st == 10) {
        sWork_mov_parent->fa90 = 0x20;
        return TRUE;
    }
    if (st == 0xc) {
        sWork_mov_parent->fa90 = 0x22;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
