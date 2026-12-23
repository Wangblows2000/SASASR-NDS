/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sMultibootParent[];
s32 MultibootParent_OnParentState();

void MultibootParent_ParentStateCallback(s32 p0, s32 p1, s32 p2) {
    MultibootParent_OnParentState(*(u32 *)sMultibootParent, p0, p1, p2);
}

#pragma thumb reset
