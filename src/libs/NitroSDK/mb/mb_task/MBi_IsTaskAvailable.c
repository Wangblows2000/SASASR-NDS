/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTaskWork_mb_task[];

s32 MBi_IsTaskAvailable(void) {
    if (*(u32 *)sTaskWork_mb_task != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
