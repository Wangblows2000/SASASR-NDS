#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudWinStars.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"

#pragma thumb on

void MissionCollectMode_DrawDebugText(s32 p0) {
    ((s32 (*)())MissionMode_unk_02021674)(p0, -32, 7);
    ((s32 (*)())MissionMode_DrawDebugTimer)(p0, -32, 9);
}

void MissionCollectMode_FinaliseScore(void) {
}

void MissionCollectMode_DrawFinishedDebugText(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x78))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x78));
}

void MissionCollectMode_OnCollectibleCreated(s32 p0) {
    *(u32 *)((u8 *)p0 + 0x214) = (*(u32 *)((u8 *)p0 + 0x214) + 0x1);
    *(u32 *)((u8 *)p0 + 0x218) = (*(u32 *)((u8 *)p0 + 0x218) + 0x1);
}

void MissionCollectMode_OnCollectibleCollected(s32 p0) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x218) - 0x1);
    *(u32 *)((u8 *)p0 + 0x218) = t0;
    ((s32 (*)())HudWinStars_RequestStars)(*(u32 *)((u8 *)&gHudWinStars), 5, t0);
}

s32 MissionCollectMode_OnTrapHitRacer(void) {
    return 0;
}

void MissionCollectMode_OnRacerCollision(void) {
}

void MissionCollectMode_OnTimeOut(u8 *p0) {
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 8, 0, 1);
    Racer_FinishRace((Racer *)*(u32 *)((u8 *)p0 + 0x8), 1, 0);
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
}

s32 MissionAvoidMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x208) = 0;
    *(u8 *)((u8 *)p0 + 0x210) = 0;
    *(u32 *)((u8 *)p0 + 0x20c) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
    *(u8 *)((u8 *)p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionAvoidMode_vtable;
    return (s32)p0;
}

void MissionAvoidMode_Init(MissionAvoidMode *p) {
    MissionMode_Init((MissionMode *)p);
    Hud_AddMissionElements(*(void **)((*(u8 * *)&gRace) + 0x4c), 8);
    Race_SetTimer((s32)(*(u8 * *)&gRace), *(u32 *)((*(u8 * *)&gGameData) + 0xb20), 1);
    RacerCounters_Set((UnkStruct_020208e0 *)((u32)p->base.localRacer + 0x7b4), 6, *(s32 *)((*(u8 * *)&gGameData) + 0xbc0), 0);
    RacerCounters_Set((UnkStruct_020208e0 *)((u32)p->base.localRacer + 0x7b4), 10, 10, 0);
    (*(u8 * *)&gGameData)[0xbcc] = 1;
}
#pragma thumb reset

