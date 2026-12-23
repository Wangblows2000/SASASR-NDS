/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetByProfileId();
s32 DWCi_NodeInfoList_GetSelf();
s32 DWCi_GetGT2ConnectionByAid();

s32 DWCi_NodeInfoList_IsUnconnected(void) {
    s32 t0 = DWCi_NodeInfoList_GetByProfileId();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DWCi_NodeInfoList_GetSelf(t0);
    if (t0 == t1) {
        return 0;
    }
    s32 t2 = DWCi_GetGT2ConnectionByAid(*(u8 *)((u8 *)t0 + 0x16));
    if (t2 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
