#include <nitro/types.h>
#include <w29/rect.h>

#pragma thumb on

void DWCUtilScrollBar_GetPartRect(s32 sel, UnkRect_w29 *r);
BOOL DWCUtilInput_IsTouchHeld(UnkRect_w29 *r);

s32 DWCUtilScrollBar_GetHeldArrow(void) {
    UnkRect_w29 r;
    s32 i;
    for (i = 2; i <= 3; i++) {
        DWCUtilScrollBar_GetPartRect(i, &r);
        if (DWCUtilInput_IsTouchHeld(&r)) {
            return i;
        }
    }
    return 0;
}

#pragma thumb reset
