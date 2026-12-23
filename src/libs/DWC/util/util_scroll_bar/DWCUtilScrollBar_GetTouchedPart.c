#include <nitro/types.h>
#include <w29/rect.h>

#pragma thumb on

void DWCUtilScrollBar_GetPartRect(s32 sel, UnkRect_w29 *r);
BOOL DWCUtilInput_IsTouchRepeated(UnkRect_w29 *r);
BOOL DWCUtilInput_IsTouchPressed(UnkRect_w29 *r);

s32 DWCUtilScrollBar_GetTouchedPart(void) {
    UnkRect_w29 r;
    s32 i;
    i = 1;
    DWCUtilScrollBar_GetPartRect(1, &r);
    if (DWCUtilInput_IsTouchRepeated(&r)) {
        return i;
    }
    for (i = 2; i <= 3; i++) {
        DWCUtilScrollBar_GetPartRect(i, &r);
        if (DWCUtilInput_IsTouchRepeated(&r)) {
            return i;
        }
    }
    i = 4;
    DWCUtilScrollBar_GetPartRect(4, &r);
    if (!DWCUtilInput_IsTouchPressed(&r)) {
        i = 0;
    }
    return i;
}

#pragma thumb reset
