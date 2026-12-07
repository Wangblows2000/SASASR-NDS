/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd40[];

s32 func_02075744(void) {
    if (*(u32 *)data_0211dd40 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
