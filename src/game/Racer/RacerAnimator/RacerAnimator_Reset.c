/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AnimPlayer_PlayDefault();

void RacerAnimator_Reset(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x114) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x100);
        s32 v1 = 0xc50;
        if (*(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x100) + 0xc50) != 0) {
            v1 = *(u32 *)((u8 *)t0 + (v1 - 0x4));
        } else {
            v1 = *(u32 *)((u8 *)t0 + 0x40);
        }
        AnimPlayer_PlayDefault(*(u32 *)((u8 *)v1 + 0x10), 0, t0);
        *(u32 *)((u8 *)p0 + 0x104) = 0;
        *(u32 *)((u8 *)p0 + 0x108) = 0xf;
        *(u32 *)((u8 *)p0 + 0x10c) = 0xf;
    }
}

#pragma thumb reset
