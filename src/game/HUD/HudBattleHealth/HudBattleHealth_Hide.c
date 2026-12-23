/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 HudBattleHealth_HideSprites();

void HudBattleHealth_Hide(u8 *p0) {
    HudBattleHealth_HideSprites(p0, ((u8 *)p0 + 0x4c), 6);
    HudBattleHealth_HideSprites(p0, ((u8 *)p0 + 0x34), 6);
    HudBattleHealth_HideSprites(p0, ((u8 *)p0 + 0x8), 0xb);
    *(u8 *)((u8 *)p0 + 0x7) = 0;
}

#pragma thumb reset
