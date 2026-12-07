/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02015dd0(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0xc) = 1;
}

#pragma thumb reset
