/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();

s32 DWCi_NodeInfoList_GetCount(void) {
    s32 t0 = DWCi_GetMatchCnt();
    return *(u32 *)((u8 *)t0 + 0x50);
}

#pragma thumb reset
