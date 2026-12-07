/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212028c[];

s32 func_0207f178(void) {
    return *(u8 *)data_0212028c;
}

#pragma thumb reset
