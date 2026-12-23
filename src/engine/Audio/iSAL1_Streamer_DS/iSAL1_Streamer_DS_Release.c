/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Release();

s32 iSAL1_Streamer_DS_Release(void) {
    s32 t0 = iSAL1_Streamer_Release();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
