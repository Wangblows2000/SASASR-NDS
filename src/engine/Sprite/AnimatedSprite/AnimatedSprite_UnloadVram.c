/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Sprite_UnloadVram();

void AnimatedSprite_UnloadVram(void) {
    Sprite_UnloadVram();
}

#pragma thumb reset
