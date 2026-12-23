/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f0[];
s32 PMi_InsertList();

void PM_PrependPreSleepCallback(s32 p0) {
    PMi_InsertList(data_0212b6f0, p0, -255, 1);
}

#pragma thumb reset
