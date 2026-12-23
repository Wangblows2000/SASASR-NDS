/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gRace[];
s32 Race_GetLocalRacer();
s32 Race_GetTimer();
s32 Hud_QueueMessage();

void GameMode_UpdateTimeWarning(u8 *p0) {
    s32 t0 = Race_GetLocalRacer(*(u32 *)gRace);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)t0 + 0xacc) == 0) {
            s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
            s32 t2 = Race_GetTimer(*(u32 *)gRace, 0xacc);
            *(u32 *)((u8 *)p0 + 0x4) = t2;
            if ((u32)t1 >= (u32)0x12c) {
                if ((u32)t2 < (u32)0x12c) {
                    Hud_QueueMessage(*(u32 *)((u8 *)*(u32 *)gRace + 0x4c), 0x5af27599, 0x78);
                }
            }
        }
    }
}

#pragma thumb reset
