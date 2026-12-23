#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} UnkStruct_020ec838;

extern UnkStruct_020ec838 kMultibootGameInfo;
extern u64 sMultibootVolatileCounter;

void MB_SetUserVolatData(s32, void *, u32);

void MultibootParent_SendVolatileData(s32 a) {
    if (a == kMultibootGameInfo.f14) {
        sMultibootVolatileCounter++;
        MB_SetUserVolatData(a, &sMultibootVolatileCounter, 8);
    }
}

#pragma thumb reset
