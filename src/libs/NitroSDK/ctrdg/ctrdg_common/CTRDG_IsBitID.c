/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CTRDG_IsExisting();
s32 CTRDGi_IsBitIDAtInit();

s32 CTRDG_IsBitID(s32 p0) {
    s32 t0 = CTRDG_IsExisting();
    if (t0 != 0) {
        s32 t1 = CTRDGi_IsBitIDAtInit(p0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
