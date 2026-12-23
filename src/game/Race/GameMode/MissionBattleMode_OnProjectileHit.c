#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x50];
    u8 *f50;
    u8 pad54[0xa0 - 0x54];
    s32 fa0;
} UnkX_02023170;

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x214 - 0xc];
    s32 f214;
    s32 f218[8];
} UnkObj_02023170;

extern u8 *gRace;
void Racer_SetHealth(u8 *, s32);
void Racer_FinishRace(u8 *, s32, s32);
void Hud_QueueNameMessage(void *, u32, s32, s32);
void Racer_SetPickup(u8 *, s32, s32);
void Race_CountStillRacing(u8 *);

BOOL MissionBattleMode_OnProjectileHit(UnkObj_02023170 *o, u8 *e, UnkX_02023170 *x) {
    BOOL ret;

    if (o->f8[0xacc] != 0) {
        return TRUE;
    }
    if (x->fa0 == 15) {
        return FALSE;
    }
    ret = FALSE;
    if (e[0xacc] == 0 && o->f218[*(s32 *)(e + 0x69c)] > 0) {
        if (e != o->f8 && x->f50 != o->f8) {
            return ret;
        }
        o->f218[*(s32 *)(e + 0x69c)]--;
        Racer_SetHealth(e, o->f218[*(s32 *)(e + 0x69c)]);
        if (o->f218[*(s32 *)(e + 0x69c)] == 0) {
            Racer_FinishRace(e, 1, 0);
            e[0x810] = 0;
            e[0xace] = 1;
            o->f218[-1]--;
            if (e != o->f8) {
                Hud_QueueNameMessage(*(void **)(gRace + 0x4c), 0xe35153f9, *(s32 *)(e + 0x83c), 30);
            }
        } else if (x->f50 == o->f8 && *(s32 *)(e + 0x834) == 1) {
            ret = TRUE;
            Racer_SetPickup(e, 1, 1);
        }
        Race_CountStillRacing(gRace);
    }
    return ret;
}

#pragma thumb reset
