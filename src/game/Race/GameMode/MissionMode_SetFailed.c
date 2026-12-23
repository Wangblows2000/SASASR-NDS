/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gMissionResult[];
s32 MissionResult_SetFailed();

void MissionMode_SetFailed(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x212) = 1;
    MissionResult_SetFailed(*(u32 *)gMissionResult, 1, 0x212);
}

#pragma thumb reset
