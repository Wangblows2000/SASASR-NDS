#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

BOOL MB_CommIsBootable(u16 aid);

BOOL DWCi_MOV_MBP_IsBootableAll(void) {
    u16 aid;
    if (sWork_mov_mbp->f2 == 0) {
        return FALSE;
    }
    for (aid = 1; aid < 16; aid++) {
        if ((sWork_mov_mbp->f2 & (1 << aid)) && !MB_CommIsBootable(aid)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
