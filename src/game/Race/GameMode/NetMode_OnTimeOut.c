#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gRacers[];
void Racer_FinishRace(u8 *, s32, s32);
typedef struct { u8 pad[8]; u8 *f8; } UnkStruct_02023aa8;
void NetMode_OnTimeOut(UnkStruct_02023aa8 *p) {
    s32 i;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        u8 *e = gRacers[i];
        if (e[0xacc] == 0) {
            Racer_FinishRace(e, 0, 1);
        }
    }
    p->f8[0xace] = 1;
}
#pragma thumb reset
