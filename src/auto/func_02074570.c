/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd0c[];

s32 func_02074570(void) {
    return (s32)data_0211dd0c;
}

#pragma thumb reset
