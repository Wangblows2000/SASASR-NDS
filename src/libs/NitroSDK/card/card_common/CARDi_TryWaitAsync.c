/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_common[];

s32 CARDi_TryWaitAsync(void) {
    if ((4 & *(u32 *)((u8 *)cardi_common + 0x4)) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
