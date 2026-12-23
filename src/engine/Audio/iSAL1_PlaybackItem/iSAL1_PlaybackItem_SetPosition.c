/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 iSAL1_PlaybackItem_SetPosition(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p0 + 0x40) = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x44) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x48) = *(u32 *)((u8 *)p1 + 0x8);
    *(u32 *)((u8 *)p0 + 0x4c) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0x50) = *(u32 *)((u8 *)p2 + 0x4);
    *(u32 *)((u8 *)p0 + 0x54) = *(u32 *)((u8 *)p2 + 0x8);
    *(u8 *)((u8 *)p0 + 0x74) = 1;
    return 0;
}

#pragma thumb reset
