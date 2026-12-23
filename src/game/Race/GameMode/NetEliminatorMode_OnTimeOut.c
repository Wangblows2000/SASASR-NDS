#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gGameData;
s32 Race_CountStillRacing(void *);
void Racer_FinishRace(u8 *, s32, s32);
void STAudio_Play(u32, s32, s32);
void Race_SetTimer(void *, u32, s32);
typedef struct { u8 pad[8]; u8 *f8; u32 fc; } UnkStruct_02024140;
void NetEliminatorMode_OnTimeOut(UnkStruct_02024140 *p) {
    s32 r = Race_CountStillRacing(gRace);
    if (*(s32 *)(p->f8 + 0xb58) >= r) {
        if (*(u32 *)(p->f8 + 0xaa8) - p->fc >= *(s32 *)(gGameData + 0xb20) / 2) {
            Racer_FinishRace(p->f8, 1, 0);
            p->f8[0x810] = 0;
            p->f8[0xace] = 1;
            p->f8[0x7e8] = 0;
            STAudio_Play(0xc1489c3f, 0, 0);
            return;
        }
    }
    Race_SetTimer(gRace, *(u32 *)(gGameData + 0xb20), 1);
}
#pragma thumb reset
