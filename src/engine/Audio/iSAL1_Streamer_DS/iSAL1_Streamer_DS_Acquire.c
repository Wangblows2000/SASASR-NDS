/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_Streamer_Acquire();

s32 iSAL1_Streamer_DS_Acquire(void) {
    s32 t0 = iSAL1_Streamer_Acquire();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
