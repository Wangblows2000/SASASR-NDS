/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f8[];
s32 PMi_InsertList();

void PM_AppendPostSleepCallback(s32 p0) {
    PMi_InsertList(data_0212b6f8, p0, 0xff, 0);
}

#pragma thumb reset
