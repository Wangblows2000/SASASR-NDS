/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetByAid();
s32 DWCi_NodeInfoList_RemoveByAid();

s32 DWCi_DeleteNodeByAid(s32 p0) {
    s32 t0 = DWCi_NodeInfoList_GetByAid();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = *(u32 *)t0;
    DWCi_NodeInfoList_RemoveByAid(p0);
    return t1;
}

#pragma thumb reset
