/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NetBattleMode_vtable[];

void NetBattleMode_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)p0 = (u32)NetBattleMode_vtable;
}

#pragma thumb reset
