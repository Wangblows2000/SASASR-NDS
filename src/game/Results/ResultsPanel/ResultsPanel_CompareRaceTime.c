/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ResultsPanel_CompareRaceTime(u8 *p0, u8 *p1) {
    return (*(u32 *)((u8 *)*(u32 *)p0 + 0x8) - *(u32 *)((u8 *)*(u32 *)p1 + 0x8));
}

#pragma thumb reset
