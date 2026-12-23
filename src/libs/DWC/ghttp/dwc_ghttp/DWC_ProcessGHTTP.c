/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_IsError();
s32 ghttpThink();

s32 DWC_ProcessGHTTP(void) {
    s32 t0 = DWCi_IsError();
    if (t0 != 0) {
        return 0;
    }
    ghttpThink(t0);
    return 1;
}

#pragma thumb reset
