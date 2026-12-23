/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 IsChildAidValid(s32 p0) {
    if ((u32)(s32)p0 >= (u32)1) {
        if ((u32)(s32)p0 <= (u32)0xf) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
