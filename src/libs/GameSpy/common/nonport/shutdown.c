/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Shutdown();
s32 CheckRcode();

void shutdown(void) {
    s32 t0 = SOC_Shutdown();
    CheckRcode(t0, -1);
}

#pragma thumb reset
