#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStruct_02021a6c;

extern u8 *gRace;
extern u8 *gGameData;
s32 Race_CountStillRacing(void *);
u8 *MissionMode_FindRacerByPosition(UnkStruct_02021a6c *, s32);
void Racer_FinishRace(u8 *, s32, s32);
void STAudio_Play(u32, s32, s32);
void STAudio_SetFreqOffset(u32, s32 *);
void Hud_QueueNameMessage(void *, u32, u32, s32);
void Race_SetTimer(void *, u32, s32);

void MissionEliminatorMode_OnTimeOut(UnkStruct_02021a6c *p) {
    s32 n = Race_CountStillRacing(gRace);
    u8 *obj = MissionMode_FindRacerByPosition(p, n);
    Racer_FinishRace(obj, 1, 0);
    obj[0x810] = 0;
    if (obj != p->f8) {
        obj[0xace] = 1;
        obj[0x7e8] = 0;
    }
    if (obj == p->f8) {
        STAudio_Play(0xc1489c3f, 0, 0);
    } else {
        s32 tmp = 0x1000;
        STAudio_SetFreqOffset(0x919ec5a3, &tmp);
        STAudio_Play(0x919ec5a3, 0, 0);
        if (n > 2) {
            Hud_QueueNameMessage(*(void **)(gRace + 0x4c), 0xe35153f9, *(u32 *)(obj + 0x83c), 60);
        }
    }
    if (p->f8[0xacc] == 0) {
        Race_SetTimer(gRace, *(u32 *)(gGameData + 0xb20), 1);
    }
}

#pragma thumb reset
