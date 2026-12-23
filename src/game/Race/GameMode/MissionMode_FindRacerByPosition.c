#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gRacers[];
u8 *MissionMode_FindRacerByPosition(void *unused, s32 id) {
    s32 i = 0;
    s32 n = *(s32 *)(gRace + 0x774);
    u8 *obj;
    while (i < n) {
        obj = gRacers[i];
        if (id == *(s32 *)(obj + 0xb58)) {
            return obj;
        }
        i++;
    }
    return NULL;
}
#pragma thumb reset
