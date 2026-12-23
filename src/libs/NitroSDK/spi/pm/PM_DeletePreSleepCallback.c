/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6f0[];
s32 PMi_DeleteList();

void PM_DeletePreSleepCallback(s32 p0) {
    PMi_DeleteList(data_0212b6f0, p0);
}

#pragma thumb reset
