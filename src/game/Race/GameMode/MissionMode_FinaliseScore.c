/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
extern u8 gRace[];
s32 Race_GetTimer();
s32 MissionMode_ResetScore();

void MissionMode_FinaliseScore(s32 p0) {
    s32 t0 = *(u32 *)gGameData;
    if (*(u32 *)((u8 *)*(u32 *)gGameData + 0xb20) != 0) {
        s32 t1 = Race_GetTimer(*(u32 *)gRace, t0);
        if (t1 == 0) {
            if (*(u8 *)((u8 *)p0 + 0x211) != 0) {
                MissionMode_ResetScore(p0);
            }
        }
    }
}

#pragma thumb reset
