/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sFreeList[];
s32 NNS_FndGetNextListObject();
extern u8 sPrioList[];
s32 ForceStopSeq();
s32 NNS_FndRemoveListObject();
s32 InsertPrioList();

s32 AllocSeqPlayer(s32 p0) {
    s32 t0 = NNS_FndGetNextListObject(sFreeList, 0);
    s32 v1 = t0;
    if (t0 == 0) {
        s32 t2 = NNS_FndGetNextListObject(sPrioList, 0);
        s32 t3 = *(u8 *)(t2 + 0x3d);
        if ((s32)p0 < t3) {
            return 0;
        }
        ForceStopSeq(t2, t3);
        v1 = t2;
    }
    NNS_FndRemoveListObject(sFreeList, v1);
    *(u8 *)(v1 + 0x3d) = p0;
    InsertPrioList(v1);
    return v1;
}

#pragma thumb reset
