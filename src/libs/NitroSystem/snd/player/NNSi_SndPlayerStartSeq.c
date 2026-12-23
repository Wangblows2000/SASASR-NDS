/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SND_PrepareSeq();
s32 SND_SetTrackAllocatableChannel();
s32 InitPlayer();
s32 SND_GetCurrentCommandTag();

void NNSi_SndPlayerStartSeq(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    SND_PrepareSeq(*(u8 *)((u8 *)p0 + 0x3c));
    s32 t1 = *(u32 *)((u8 *)t0 + 0x1c);
    if (t1 != 0) {
        SND_SetTrackAllocatableChannel(*(u8 *)((u8 *)p0 + 0x3c), 0xffff, t1);
    }
    InitPlayer(p0);
    s32 t2 = SND_GetCurrentCommandTag();
    *(u32 *)((u8 *)p0 + 0x30) = t2;
    *(u8 *)((u8 *)p0 + 0x2f) = 1;
    *(u8 *)((u8 *)p0 + 0x2c) = 1;
}

#pragma thumb reset
