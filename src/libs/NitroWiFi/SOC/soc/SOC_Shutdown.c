/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCL_Shutdown();

void SOC_Shutdown(void) {
    SOCL_Shutdown();
}

#pragma thumb reset
