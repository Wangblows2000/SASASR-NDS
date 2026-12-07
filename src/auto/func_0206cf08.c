/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206cf08(s32 p0, u8 *p1) {
    return *(u32 *)*(u32 *)p1;
}

#pragma thumb reset
