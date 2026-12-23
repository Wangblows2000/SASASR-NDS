/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();

s32 DWCi_NodeInfoList_GetHost(void) {
    s32 t0 = DWCi_GetMatchCnt();
    s32 t1 = *(u32 *)((u8 *)t0 + 0x50);
    if (t1 >= 1) {
        s32 t2 = DWCi_GetMatchCnt(t1);
        return (t2 + 0x54);
    }
    return 0;
}

#pragma thumb reset
