/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02012c98(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x8) = 1;
}

#pragma thumb reset
