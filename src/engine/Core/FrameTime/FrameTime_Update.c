#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02115124 {
    u32 ms;
    u32 us;
    u64 last;
} UnkStruct_02115124;

extern UnkStruct_02115124 gFrameTime;
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64 a, u64 b);

void FrameTime_Update(void) {
    u64 t = OS_GetTick();
    gFrameTime.us = (u32)_ll_udiv((t - gFrameTime.last) * 64000, 0x82ea);
    gFrameTime.ms = gFrameTime.us / 1000;
    gFrameTime.last = t;
}

#pragma thumb reset
