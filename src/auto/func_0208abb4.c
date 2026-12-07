/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212037c[];

void func_0208abb4(s32 p0) {
    *(u16 *)*(u32 *)data_0212037c = p0;
}

#pragma thumb reset
