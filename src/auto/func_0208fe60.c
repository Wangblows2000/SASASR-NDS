/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212043c[];

void func_0208fe60(void) {
    *(u32 *)((u8 *)data_0212043c + 0xc) = 0;
}

#pragma thumb reset
