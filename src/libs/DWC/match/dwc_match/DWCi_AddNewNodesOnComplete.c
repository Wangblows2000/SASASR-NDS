/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_IsFullmeshTopology();
s32 DWCi_AddNewNodesFullmesh();
s32 DWCi_AddNewNodes();

void DWCi_AddNewNodesOnComplete(void) {
    s32 t0 = DWCi_GetMatchCnt();
    *(u8 *)((u8 *)t0 + 0x5f9) = 0;
    s32 t1 = DWCi_IsFullmeshTopology(t0, 0x5f9, 0);
    if (t1 != 0) {
        DWCi_AddNewNodesFullmesh();
        return;
    }
    DWCi_AddNewNodes();
}

#pragma thumb reset
