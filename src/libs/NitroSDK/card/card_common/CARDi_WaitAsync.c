/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_common[];
s32 CARDi_WaitTask();

void CARDi_WaitAsync(void) {
    CARDi_WaitTask(cardi_common, 0, 0, 0);
}

#pragma thumb reset
