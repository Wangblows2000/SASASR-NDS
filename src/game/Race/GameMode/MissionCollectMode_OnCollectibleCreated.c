/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MissionCollectMode_OnCollectibleCreated(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x214) = (*(u32 *)((u8 *)p0 + 0x214) + 0x1);
    *(u32 *)((u8 *)p0 + 0x218) = (*(u32 *)((u8 *)p0 + 0x218) + 0x1);
}

#pragma thumb reset
