#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "engine/Audio/STAudio.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudMinimap.h"
#include "game/HUD/MinimapItem.h"
#include "game/Items/Projectile.h"
#include "game/Race/Race.h"
#include "game/Race/RacerCounters.h"
#include "game/Racer/Racer.h"
#include "libs/Runtime/cplus/exception_support.h"

#pragma thumb on

void MissionAvoidMode_DrawDebugText(s32 p0) {
    ((s32 (*)())MissionMode_unk_02021678)(p0, -32, 7);
    ((s32 (*)())MissionMode_unk_0202167c)(p0, -32, 8);
    ((s32 (*)())MissionMode_unk_02021674)(p0, -32, 9);
    ((s32 (*)())MissionMode_DrawDebugTimer)(p0, -32, 0xa);
}

void MissionAvoidMode_FinaliseScore(void) {
}

void MissionAvoidMode_DrawFinishedDebugText(s32 p0) {
    ((s32 (*)())MissionMode_unk_02021678)(p0, 0xd, 7);
    ((s32 (*)())MissionMode_unk_02021674)(p0, 0xd, 8);
    ((s32 (*)())MissionMode_DrawDebugTimer)(p0, 0xd, 9);
}

s32 MissionAvoidMode_OnTrapHitRacer(MissionAvoidMode *p, u32 a) {
    u32 f = (u32)p->base.localRacer;
    if (a == f) {
        s32 v = *(s32 *)(f + 0x7d0) - 10;
        if (v < 0) v = 0;
        RacerCounters_Set((UnkStruct_020208e0 *)(f + 0x7b4), 6, v, 1);
        if (v == 0) {
            Racer_FinishRace((Racer *)(u32)p->base.localRacer, 1, 0);
        }
    }
    return 0;
}

void MissionAvoidMode_OnTimeOut(u8 *p0) {
    RacerCounters_Set((UnkStruct_020208e0 *)(*(u32 *)((u8 *)p0 + 0x8) + 0x7b4), 6, 0, 1);
    Racer_FinishRace((Racer *)*(u32 *)((u8 *)p0 + 0x8), 1, 0);
    STAudio_Play((const char *)0xc1489c3f, 0, 0);
}

u8 *MissionAirTargetMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)(p0 + 0x8) = 0;
    *(u32 *)(p0 + 0x208) = 0;
    *(u8 *)(p0 + 0x210) = 0;
    *(u32 *)(p0 + 0x20c) = 0;
    *(u8 *)(p0 + 0x211) = 0;
    *(u8 *)(p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionAirTargetMode_vtable;
    __cxa_vec_ctor(p0 + 0x220, 3, 0x14, ((void (*)(void *))MinimapItem_ctor), ((void (*)(void *))MinimapItem_dtor));
    return p0;
}

u8 *MissionAirTargetMode_dtor(u8 *p) {
    *(u32 *)p = (u32)MissionAirTargetMode_vtable;
    if (gMinimap != NULL) {
        s32 n = *(s32 *)(p + 0xc);
        s32 i;
        if (n > 3) n = 3;
        for (i = 0; i < n; i++) {
            Minimap_RemoveItem(gMinimap, (MinimapItem *)(p + 0x220 + i * 0x14));
        }
    }
    __cxa_vec_cleanup(p + 0x220, 3, 0x14, ((void (*)(void *))MinimapItem_dtor));

    return p;
}

void _ZdlPv(void *);
u8 *MissionAirTargetMode_deletingDtor(u8 *p) {
    *(u32 *)p = (u32)MissionAirTargetMode_vtable;
    if (gMinimap != NULL) {
        s32 n = *(s32 *)(p + 0xc);
        s32 i;
        if (n > 3) n = 3;
        for (i = 0; i < n; i++) {
            Minimap_RemoveItem(gMinimap, (MinimapItem *)(p + 0x220 + i * 0x14));
        }
    }
    __cxa_vec_cleanup(p + 0x220, 3, 0x14, ((void (*)(void *))MinimapItem_dtor));
    _ZdlPv(p);
    return p;
}

void MissionAirTargetMode_Init(s32 p0) {
    MissionMode_Init((MissionMode *)p0);
    Hud_AddMissionElements((void *)*(u32 *)((u8 *)*(u32 *)((u8 *)&gRace) + 0x4c), 9);
    Race_SetTimer(*(u32 *)((u8 *)&gRace), *(u32 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xb20), 1);
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gGameData) + 0xbd5) = 0;
    *(u8 *)((u8 *)p0 + 0x211) = 0;
}

#pragma thumb reset

