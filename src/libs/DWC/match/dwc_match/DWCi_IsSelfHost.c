/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_NodeInfoList_GetByIndex();
s32 DWCi_GetMatchCnt();

s32 DWCi_IsSelfHost(void) {
    s32 t0 = DWCi_NodeInfoList_GetByIndex(0);
    s32 v1 = 0;
    if (t0 != 0) {
        s32 t2 = DWCi_GetMatchCnt();
        s32 v3 = v1;
        if (*(u32 *)t0 == *(u32 *)((u8 *)t2 + 0x678)) {
            v3 = 1;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
