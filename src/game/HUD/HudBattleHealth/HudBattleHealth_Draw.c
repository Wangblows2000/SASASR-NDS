/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 HudBattleHealth_DrawSprites();

void HudBattleHealth_Draw(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        HudBattleHealth_DrawSprites(p0, ((u8 *)p0 + 0x4c), 6);
        HudBattleHealth_DrawSprites(p0, ((u8 *)p0 + 0x34), 6);
        HudBattleHealth_DrawSprites(p0, ((u8 *)p0 + 0x8), 0xb);
    }
}

#pragma thumb reset
