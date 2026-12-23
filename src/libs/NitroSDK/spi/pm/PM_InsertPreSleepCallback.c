/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f0[];
s32 PMi_InsertList();

void PM_InsertPreSleepCallback(s32 p0, s32 p1) {
    PMi_InsertList(data_0212b6f0, p0, p1, 0);
}

#pragma thumb reset
