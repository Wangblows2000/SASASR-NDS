/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 IsChildAidValid();
extern u8 gMBParentWork[];
s32 MBi_CommChangeParentStateCallbackOnly();

void MBi_CommChangeParentState(s32 p0, s32 p1, s32 p2) {
    s32 t0 = IsChildAidValid();
    if (t0 != 0) {
        *(u32 *)((u8 *)(*(u32 *)gMBParentWork + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x14e8) = p1;
    }
    MBi_CommChangeParentStateCallbackOnly(p0, p1, p2);
}

#pragma thumb reset
