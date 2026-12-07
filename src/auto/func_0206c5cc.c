/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_0206c5cc(u8 *p0) {
    *(u16 *)p0 = (*(u16 *)p0 + 0x1);
}

#pragma thumb reset
