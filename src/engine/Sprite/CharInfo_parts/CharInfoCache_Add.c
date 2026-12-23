#include <nitro/types.h>
#include "engine/Sprite/CharInfo.h"
#include "engine/Sprite/AnimatedSprite.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void CharInfoCache_Add(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)p0 = 0;
    CharInfoTree_Insert((UnkTree_0203e414 *)((u8 *)&sCharInfoTree), (AnimatedSprite *)p0);
}

#pragma thumb reset
