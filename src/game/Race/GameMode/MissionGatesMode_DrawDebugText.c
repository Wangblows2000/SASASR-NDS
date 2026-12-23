#include <nitro/types.h>

#pragma thumb on

void MissionMode_unk_02021678(void *, s32, s32);
void MissionMode_unk_0202167c(void *, s32, s32);
void MissionMode_unk_02021674(void *, s32, s32);
void MissionMode_DrawDebugTimer(void *, s32, s32);

void MissionGatesMode_DrawDebugText(void *p) {
    MissionMode_unk_02021678(p, -32, 8);
    MissionMode_unk_0202167c(p, -32, 9);
    MissionMode_unk_02021674(p, -32, 10);
    MissionMode_DrawDebugTimer(p, -32, 11);
}

#pragma thumb reset
