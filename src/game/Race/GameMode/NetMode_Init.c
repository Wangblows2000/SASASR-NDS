#include <nitro/types.h>
#pragma thumb on
extern u8 *gGameData;
extern u8 *gRacers[];
void NetMode_Init(u8 **p) {
    s32 i;
    for (i = 0; i < *(s32 *)(gGameData + 0xb0c); i++) {
        p[2] = gRacers[i];
        if (*(s32 *)(p[2] + 0x834) == 0) break;
    }
}
#pragma thumb reset
