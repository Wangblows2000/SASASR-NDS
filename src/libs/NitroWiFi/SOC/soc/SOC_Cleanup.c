/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCL_Cleanup();

void SOC_Cleanup(void) {
    SOCL_Cleanup();
}

#pragma thumb reset
