/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212037c[];

s32 func_0208abc0(void) {
    return *(u16 *)*(u32 *)data_0212037c;
}

#pragma thumb reset
