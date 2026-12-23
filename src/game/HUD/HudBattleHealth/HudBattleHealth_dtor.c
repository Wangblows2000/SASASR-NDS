/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 HudBattleHealth_vtable[];
s32 HudBattleHealth_DeleteSprites();

s32 HudBattleHealth_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudBattleHealth_vtable;
    HudBattleHealth_DeleteSprites(p0, ((u8 *)p0 + 0x4c), 6);
    HudBattleHealth_DeleteSprites(p0, ((u8 *)p0 + 0x8), 0xb);
    HudBattleHealth_DeleteSprites(p0, ((u8 *)p0 + 0x34), 6);
    return (s32)p0;
}

#pragma thumb reset
