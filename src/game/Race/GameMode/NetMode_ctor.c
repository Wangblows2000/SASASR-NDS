/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NetMode_vtable[];

void NetMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)NetMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
}

#pragma thumb reset
