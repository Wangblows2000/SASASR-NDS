/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GetBGExtPlttSlot();
s32 LoadBGPlttToExtendedPltt();
s32 LoadBGPlttToNormalPltt();

void LoadBGPltt(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p1 != 0) {
        s32 t0 = GetBGExtPlttSlot();
        LoadBGPlttToExtendedPltt(t0, p2, p3);
        return;
    }
    LoadBGPlttToNormalPltt(p0, p2, p3);
}

#pragma thumb reset
