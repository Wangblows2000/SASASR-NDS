/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Cleanup();
s32 AOSS_Disconnect();

s32 AOSS_StopNetwork(void) {
    s32 t0 = SOC_Cleanup();
    if (t0 < 0) {
        return -1;
    }
    s32 t1 = AOSS_Disconnect(t0);
    s32 v2 = t1;
    if (t1 != 0) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return -v2;
}

#pragma thumb reset
