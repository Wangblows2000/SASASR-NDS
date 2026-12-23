/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWC_IsServerMyself();
s32 DWCi_CloseConnectionHardByAid();

s32 DWC_CloseConnectionHard(s32 p0) {
    s32 t0 = DWC_IsServerMyself();
    if (t0 != 0) {
        s32 t1 = DWCi_CloseConnectionHardByAid(p0);
        return t1;
    }
    return -3;
}

#pragma thumb reset
