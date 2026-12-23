/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AddNewNodes();
s32 DWCi_GetMatchCnt();

void DWCi_AddNewNodesFullmesh(void) {
    DWCi_AddNewNodes();
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x62f) = 0;
}

#pragma thumb reset
