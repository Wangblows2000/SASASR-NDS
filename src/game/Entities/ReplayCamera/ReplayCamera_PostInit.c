/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRace[];
s32 Race_AddCameraPoint();

s32 ReplayCamera_PostInit(s32 p0) {
    Race_AddCameraPoint(*(u32 *)gRace, ((u8 *)p0 + 0x4), *(u8 *)((u8 *)p0 + 0x50));
    return 0;
}

#pragma thumb reset
