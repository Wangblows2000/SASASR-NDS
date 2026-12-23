#include <nitro/types.h>
#include "engine/Core/FrameTime.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

#pragma thumb on

void FrameTime_Update(void) {
    u64 t = OS_GetTick();
    gFrameTime.us = (u32)_ll_udiv((t - gFrameTime.lastTick) * 64000, 0x82ea);
    gFrameTime.ms = gFrameTime.us / 1000;
    gFrameTime.lastTick = t;
}

#pragma thumb reset
