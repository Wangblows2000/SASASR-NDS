/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120f48[];
s32 current_time_hires();
extern u8 sTimers_gsLargeInt[];
extern u8 data_02120f40[];

void gsiLargeIntTimerExit(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4));
    if (t0 == 1) {
        s32 t1 = current_time_hires(t0);
        *(u32 *)((u8 *)data_02120f40 + ((s32)p0 << 4)) = (*(u32 *)((u8 *)data_02120f40 + ((s32)p0 << 4)) + (t1 - *(u32 *)((u8 *)sTimers_gsLargeInt + ((s32)p0 << 4))));
        *(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4)) = 0;
    }
}

#pragma thumb reset
