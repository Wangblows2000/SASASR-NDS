#include <nitro/types.h>
#include "game/Mission/MissionResult.h"

#pragma thumb on

s32 MissionResult_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)((u8 *)p0 + 0x11) = 0;
    *(u8 *)((u8 *)p0 + 0x12) = 0;
    return (s32)p0;
}

void MissionResult_SetMissionId(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

void MissionResult_SetCharacter(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
}

void MissionResult_SetDistance(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
}

void MissionResult_SetStars(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xc) = p1;
}

void MissionResult_SetWasQuit(u8 *p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x11) = p1;
}

void MissionResult_SetFailed(u8 *p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0x12) = p1;
}

s32 MissionResult_GetMissionId(u8 *p0) {
    return *(u32 *)p0;
}

s32 MissionResult_GetCharacter(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

s32 MissionResult_GetDistance(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x8);
}

s32 MissionResult_GetStars(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0xc);
}

s32 MissionResult_WasQuit(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0x11);
}

s32 MissionResult_HasFailed(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0x12);
}

BOOL MissionResult_IsStarringMission(void *unused, int id) {
    if (id == 9 || id == 0x12 || id == 0x1a || id == 0x21 || id == 0x27 || id == 0x2c ||
        id == 0x30 || id == 0x33 || id == 0x35 || id == 0x36) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset

