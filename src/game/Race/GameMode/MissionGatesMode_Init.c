#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 state;
    u64 mul;
    u64 add;
} UnkRng_02021d34;

typedef struct {
    u8 pad0[0x211];
    u8 f211;
    u8 pad212[2];
    u32 f214;
    u8 pad218[4];
    u32 f21c;
    u32 f220;
    u32 f224;
    u32 f228;
    u32 f22c;
} UnkStruct_02021d34;

extern u8 *gGameData;
extern u8 *gRace;
extern UnkRng_02021d34 gRandom;
void MissionMode_Init(UnkStruct_02021d34 *);
void Hud_AddMissionElements(void *, s32);
void Race_SetTimer(void *, u32, s32);

static inline u32 Rand_02021d34(u32 max) {
    gRandom.state = gRandom.mul * gRandom.state + gRandom.add;
    return (u32)(((gRandom.state >> 32) * max) >> 32);
}

void MissionGatesMode_Init(UnkStruct_02021d34 *p) {
    MissionMode_Init(p);
    *(u32 *)(gGameData + 0xb10) = 1;
    Hud_AddMissionElements(*(void **)(gRace + 0x4c), 5);
    Race_SetTimer(gRace, *(u32 *)(gGameData + 0xb20), 1);
    p->f21c = 0;
    p->f22c = 0;
    p->f214 = 0;
    p->f211 = 1;
    p->f228 = 0;
    p->f220 = Rand_02021d34(256);
    p->f224 = Rand_02021d34(256);
}

#pragma thumb reset
