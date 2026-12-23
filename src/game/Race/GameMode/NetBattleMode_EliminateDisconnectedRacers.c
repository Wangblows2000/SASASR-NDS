#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gRacers[];
extern void *data_027e018c;
s32 Racer_IsDisconnected(u8 *);
void *NetManager_GetSession(void *);
u32 NetSession_GetStartTime(void *);
void Racer_AddRaceTime(u8 *, u32);
void Racer_FinishRace(u8 *, s32, s32);
typedef struct { u8 pad[0x10]; s32 f10[1]; } UnkStruct_020243b8;
void NetBattleMode_EliminateDisconnectedRacers(UnkStruct_020243b8 *p) {
    s32 i;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        u8 *e = gRacers[i];
        if (e != NULL && Racer_IsDisconnected(e) && e[0xace] == 0) {
            u32 t = *(volatile u32 *)0x02fffc3c;
            t -= NetSession_GetStartTime(NetManager_GetSession(data_027e018c));
            Racer_AddRaceTime(e, t - *(u32 *)(e + 0xaa8));
            p->f10[*(s32 *)(e + 0x69c)] = 0;
            Racer_FinishRace(e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
        }
    }
}
#pragma thumb reset
