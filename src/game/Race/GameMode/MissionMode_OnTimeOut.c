#include <nitro/types.h>

#pragma thumb on

extern u8 *gRace;
extern u8 *gRacers[];
void Racer_FinishRace(u8 *, s32, s32);
void STAudio_Play(u32, s32, s32);

static inline void ResetA_02021354(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        u8 *obj = gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace(obj, 0, 1);
        }
    }
}

static inline void ResetB_02021354(void) {
    u8 *obj;
    s32 i;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        obj = gRacers[i];
        if (obj[0xacc] == 0) {
            Racer_FinishRace(obj, 0, 0);
            obj[0xace] = 1;
        }
    }
}

void MissionMode_OnTimeOut(void) {
    ResetA_02021354();
    ResetB_02021354();
    STAudio_Play(0xc1489c3f, 0, 0);
}

#pragma thumb reset
