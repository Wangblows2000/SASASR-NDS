/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Sprite_LoadVram();

void AnimatedSprite_LoadVram(void) {
    Sprite_LoadVram();
}

#pragma thumb reset
