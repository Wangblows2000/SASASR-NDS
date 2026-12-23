#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
void Racer_SetHealth(u8 *, s32);
void Racer_FinishRace(u8 *, s32, s32);
s32 Race_CountStillRacing(void *);
typedef struct { u8 pad[0x10]; s32 f10[1]; } UnkStruct_02024758;
void NetBattleMode_OnRacerCollision(UnkStruct_02024758 *p, u8 *e) {
    if (*(s32 *)(e + 0x834) != 2 && e[0xacc] == 0) {
        if (p->f10[*(s32 *)(e + 0x69c)] > 0) {
            p->f10[*(s32 *)(e + 0x69c)]--;
            Racer_SetHealth(e, p->f10[*(s32 *)(e + 0x69c)]);
            if (p->f10[*(s32 *)(e + 0x69c)] == 0) {
                Racer_FinishRace(e, 1, 1);
                e[0x810] = 0;
                e[0xace] = 1;
                Race_CountStillRacing(gRace);
            }
        }
    }
}
#pragma thumb reset
