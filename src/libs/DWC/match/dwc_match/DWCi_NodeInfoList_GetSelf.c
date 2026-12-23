/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_NodeInfoList_GetByProfileId();

void DWCi_NodeInfoList_GetSelf(void) {
    s32 t0 = DWCi_GetMatchCnt();
    DWCi_NodeInfoList_GetByProfileId(*(u32 *)((u8 *)t0 + 0x678), 0x678);
}

#pragma thumb reset
