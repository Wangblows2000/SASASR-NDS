#include <nitro/types.h>
#include "game/Camera/Camera.h"

#pragma thumb on

s32 TracksideCamera_GetTrackSection(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x18);
}

void TracksideCamera_Reset(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x8) = 1;
}

void PathCamera_Reset(s32 p0) {
    *(u8 *)((u8 *)p0 + 0x5c) = 1;
}

s32 PathCamera_GetTrackSection(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x58);
}

void ChaseCamera_Reset(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xb0) = 1;
}

#pragma thumb reset

