/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 MissionMode_vtable[];
extern u8 MissionHitContestMode_vtable[];

void MissionHitContestMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionHitContestMode_vtable;
}

#pragma thumb reset
