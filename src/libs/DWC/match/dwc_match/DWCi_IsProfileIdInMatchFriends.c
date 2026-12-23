#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 DWCi_GetProfileIDFromList(u8 a);

BOOL DWCi_IsProfileIdInMatchFriends(s32 v) {
    s32 i;
    s32 r;
    if (DWCi_GetMatchCnt()->unk68C == 0) {
        return FALSE;
    }
    for (i = 0; i < DWCi_GetMatchCnt()->unk6D4; i++) {
        r = DWCi_GetProfileIDFromList(DWCi_GetMatchCnt()->unk694[(u32)i]);
        if (r > 0 && r == v) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
