/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetConnectionEntryByProfileId();
s32 DWCi_NodeInfoList_GetByProfileId();

s32 DWCi_IsGt2Reachable(s32 p0, s32 p1) {
    s32 t0 = DWCi_GetConnectionEntryByProfileId(p1, 1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = DWCi_NodeInfoList_GetByProfileId(p1);
    s32 v2 = 1;
    if (t1 == 0) {
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
