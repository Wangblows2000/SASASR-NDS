/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MI_CpuCopy8();
extern u8 gRaceResults[];
s32 RaceResults_GetWins();
s32 RaceResults_SetWins();

void FrontEnd_OnPlayerDataReceived(u8 *p0, u8 *p1) {
    s32 t0 = *(u8 *)((u8 *)p1 + 0x4);
    if (t0 != 0) {
        if ((u32)t0 < (u32)2) {
            if ((u32)t0 < (u32)2) {
                MI_CpuCopy8(((u8 *)p1 + 0x5), *(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x4), 0x18);
                s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p1 + 0x4) << 2)) + 0x4) + 0x14);
                s32 t2 = RaceResults_GetWins(*(u32 *)gRaceResults, *(u8 *)p0);
                if (t1 != t2) {
                    RaceResults_SetWins(*(u32 *)gRaceResults, *(u8 *)p0, t1);
                }
            }
        }
    }
}

#pragma thumb reset
