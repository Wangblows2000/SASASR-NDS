/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AnimPlayer_Play();

void AnimPlayer_PlayDefault(s32 p0, s32 p1) {
    AnimPlayer_Play(p0, *(u32 *)((u8 *)p0 + 0x9c), 1, *(u32 *)((u8 *)p0 + 0xa4), p1, *(u32 *)((u8 *)p0 + 0xa0));
    *(u8 *)((u8 *)p0 + 0x98) = 0;
}

#pragma thumb reset
