#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    u8 f3c_0 : 1;
} UnkA_020241e8;

typedef struct {
    u8 pad0[8];
    u8 *f8;
    s32 fc;
} UnkObj_020241e8;

extern u8 *gGameData;
extern u8 *gRace;
void Racer_FinishRace(u8 *, s32, s32);
u32 Race_GetTimer(u8 *);
void Race_SetTimer(u8 *, s32, s32);
void STAudio_SetFreqOffset(u32, s32 *);
void STAudio_Play(u32, s32, s32);
s32 Race_CountStillRacing(u8 *);
void Hud_QueueNameMessage(void *, u32, s32, s32);

void NetEliminatorMode_ReadRacerState(UnkObj_020241e8 *o, UnkA_020241e8 *a, u8 *e) {
    u8 *g;
    s32 v;

    if (e[0xace] != 0) {
        return;
    }
    if (!a->f3c_0) {
        return;
    }
    if (e[0x975] == 0) {
        e[0x975] = 1;
    }
    Racer_FinishRace(e, 1, 1);
    e[0x810] = 0;
    e[0xace] = 1;
    e[0x7e8] = 0;
    o->fc = *(s32 *)(o->f8 + 0xaa8);
    g = gGameData + 0xacc;
    if (Race_GetTimer(gRace) < *(s32 *)(g + 0x54) / 2) {
        Race_SetTimer(gRace, *(s32 *)(gGameData + 0xb20), 1);
    }
    v = 0x1000;
    STAudio_SetFreqOffset(0x919ec5a3, &v);
    STAudio_Play(0x919ec5a3, 0, 0);
    if (Race_CountStillRacing(gRace) > 1) {
        Hud_QueueNameMessage(*(void **)(gRace + 0x4c), 0xe35153f9, *(s32 *)(e + 0xba0) - 100, 60);
    }
}

#pragma thumb reset
