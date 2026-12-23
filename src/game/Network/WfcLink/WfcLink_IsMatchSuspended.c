/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_GetSuspendMatch();

s32 WfcLink_IsMatchSuspended(void) {
    s32 t0 = DWC_GetSuspendMatch();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
