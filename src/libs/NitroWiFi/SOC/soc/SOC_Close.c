/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCL_Close();

void SOC_Close(void) {
    SOCL_Close();
}

#pragma thumb reset
