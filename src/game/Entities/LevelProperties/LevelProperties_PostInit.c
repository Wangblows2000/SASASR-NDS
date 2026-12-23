/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gTrack[];
s32 Track_AddFogArea();

s32 LevelProperties_PostInit(u8 *p0) {
    Track_AddFogArea(*(u32 *)gTrack, ((u8 *)p0 + 0x4), *(u16 *)((u8 *)p0 + 0x5e), *(u8 *)((u8 *)p0 + 0x5c), *(u16 *)((u8 *)p0 + 0x50), *(u32 *)((u8 *)p0 + 0x54), *(u32 *)((u8 *)p0 + 0x58));
    return 0;
}

#pragma thumb reset
