/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120378[];

s32 func_0208a084(void) {
    if (*(u32 *)data_02120378 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
