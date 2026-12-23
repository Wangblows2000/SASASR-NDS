/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120f48[];
extern u8 data_02120f44[];
s32 current_time_hires();
extern u8 sTimers_gsLargeInt[];

void gsiLargeIntTimerEnter(s32 p0) {
    if (*(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4)) == 0) {
        s32 t0 = (*(u32 *)((u8 *)data_02120f44 + ((s32)p0 << 4)) + 0x1);
        *(u32 *)((u8 *)data_02120f44 + ((s32)p0 << 4)) = t0;
        s32 t1 = current_time_hires(t0, data_02120f44);
        *(u32 *)((u8 *)sTimers_gsLargeInt + ((s32)p0 << 4)) = t1;
        *(u32 *)((u8 *)data_02120f48 + ((s32)p0 << 4)) = 1;
    }
}

#pragma thumb reset
