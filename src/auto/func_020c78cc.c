/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c78dc();
s32 func_020c0884();

void func_020c78cc(u8 *p0) {
    func_020c78dc();
    func_020c0884(*(u32 *)p0);
}

#pragma thumb reset
