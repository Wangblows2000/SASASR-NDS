/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 __float_nan[];
s32 _f2d();

void nan(void) {
    _f2d(*(u32 *)__float_nan);
}

#pragma thumb reset
