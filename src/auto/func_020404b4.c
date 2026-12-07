/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d8410();

s32 func_020404b4(u8 *p0) {
    func_020d83fc();
    s32 t0 = *(u32 *)p0;
    func_020d8410();
    return t0;
}

#pragma thumb reset
