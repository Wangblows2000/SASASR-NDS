/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 RacerAnimator_PlayAtFrame();

void Racer_PlayNetAnimation(s32 p0, u8 *p1, s32 p2) {
    RacerAnimator_PlayAtFrame(*(u32 *)((u8 *)p0 + 0x764), ((u32)(*(u32 *)((u8 *)p1 + 0x34) << 3) >> 0x1b), (*(u32 *)((u8 *)p1 + 0x30) + ((s32)p2 << 0xb)));
}

#pragma thumb reset
