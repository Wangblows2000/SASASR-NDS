/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiKeyframe_Copy();

s32 UiParticleKeyframe_Copy(u8 *p0, u8 *p1) {
    UiKeyframe_Copy();
    *(u32 *)((u8 *)p0 + 0x28) = *(u32 *)((u8 *)p1 + 0x28);
    *(u32 *)((u8 *)p0 + 0x2c) = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p0 + 0x30) = *(u32 *)((u8 *)p1 + 0x30);
    *(u32 *)((u8 *)p0 + 0x34) = *(u32 *)((u8 *)p1 + 0x34);
    *(u32 *)((u8 *)p0 + 0x38) = *(u32 *)((u8 *)p1 + 0x38);
    *(u32 *)((u8 *)p0 + 0x3c) = *(u32 *)((u8 *)p1 + 0x3c);
    *(u32 *)((u8 *)p0 + 0x40) = *(u32 *)((u8 *)p1 + 0x40);
    *(u32 *)((u8 *)p0 + 0x44) = *(u32 *)((u8 *)p1 + 0x44);
    *(u32 *)((u8 *)p0 + 0x48) = *(u32 *)((u8 *)p1 + 0x48);
    *(u32 *)((u8 *)p0 + 0x4c) = *(u32 *)((u8 *)p1 + 0x4c);
    *(u32 *)((u8 *)p0 + 0x50) = *(u32 *)((u8 *)p1 + 0x50);
    *(u32 *)((u8 *)p0 + 0x54) = *(u32 *)((u8 *)p1 + 0x54);
    *(u32 *)((u8 *)p0 + 0x58) = *(u32 *)((u8 *)p1 + 0x58);
    *(u32 *)((u8 *)p0 + 0x5c) = *(u32 *)((u8 *)p1 + 0x5c);
    *(u32 *)((u8 *)p0 + 0x60) = *(u32 *)((u8 *)p1 + 0x60);
    return (s32)p0;
}

#pragma thumb reset
