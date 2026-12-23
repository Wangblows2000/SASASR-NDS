/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NetEliminatorMode_vtable[];

void NetEliminatorMode_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)p0 = (u32)NetEliminatorMode_vtable;
}

#pragma thumb reset
