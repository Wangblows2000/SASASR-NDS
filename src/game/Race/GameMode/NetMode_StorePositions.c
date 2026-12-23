#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gRacers[];
void RacerCounters_Set(u8 *, s32, s32, s32);
void NetMode_StorePositions(void) {
    s32 i;
    for (i = 0; i < *(s32 *)(gRace + 0x774); i++) {
        u8 *e = gRacers[i];
        RacerCounters_Set(e + 0x7b4, 10, *(s32 *)(e + 0xb58), 1);
    }
}
#pragma thumb reset
