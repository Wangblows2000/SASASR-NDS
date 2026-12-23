/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_FndRemoveListObject();
extern u8 sPrioList[];
s32 InsertPlayerList();
s32 InsertPrioList();

void SetPlayerPriority(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        NNS_FndRemoveListObject(t0, p0);
        *(u32 *)((u8 *)p0 + 0x4) = 0;
    }
    NNS_FndRemoveListObject(sPrioList, p0);
    *(u8 *)((u8 *)p0 + 0x3d) = p1;
    if (t0 != 0) {
        InsertPlayerList(t0, p0);
    }
    InsertPrioList(p0);
}

#pragma thumb reset
