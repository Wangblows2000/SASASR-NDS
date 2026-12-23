/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_GetFriendStatusDataSC();

void DWC_GetFriendStatusData(s32 p0, s32 p1, s32 p2) {
    DWC_GetFriendStatusDataSC(p0, 0, 0, p1, p2);
}

#pragma thumb reset
