/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 Screen_vtable[];

void Screen_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)Screen_vtable;
}

#pragma thumb reset
