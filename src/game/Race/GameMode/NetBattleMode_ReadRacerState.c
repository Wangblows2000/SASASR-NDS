#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
void Racer_SetHealth(u8 *, s32);
void Racer_FinishRace(u8 *, s32, s32);
s32 Race_CountStillRacing(void *);
void Hud_QueueNameMessage(void *, u32, s32, s32);
typedef struct { u8 pad[0x10]; s32 f10[1]; } UnkStruct_0202486c;
void NetBattleMode_ReadRacerState(UnkStruct_0202486c *p, u8 *q, u8 *e) {
    if (q[0x3c] != p->f10[*(s32 *)(e + 0x69c)]) {
        p->f10[*(s32 *)(e + 0x69c)] = q[0x3c];
        Racer_SetHealth(e, p->f10[*(s32 *)(e + 0x69c)]);
        if (p->f10[*(s32 *)(e + 0x69c)] == 0 && e[0xacc] == 0) {
            Racer_FinishRace(e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
            if (e[0x975] == 0) {
                e[0x975] = 1;
                e[0x7e8] = 0;
                Racer_SetHealth(e, 0);
                e[0x810] = 0;
            }
            if (Race_CountStillRacing(gRace) > 1) {
                Hud_QueueNameMessage(*(void **)(gRace + 0x4c), 0xe35153f9, *(s32 *)(e + 0xba0) - 100, 60);
            }
        }
    }
}
#pragma thumb reset
