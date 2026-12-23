/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_main[];
s32 DWC_GetMyAID();
s32 DWCi_NodeInfoList_GetByAid();

s32 DWC_IsValidAID(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)sWork_dwc_main + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DWC_GetMyAID(t0);
    if ((s32)p0 == t1) {
        return 0;
    }
    s32 t2 = DWCi_NodeInfoList_GetByAid(p0);
    if (t2 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
