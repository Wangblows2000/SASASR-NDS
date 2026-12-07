/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae88();

void func_0209ae78(u8 *p0, s32 p1) {
    if ((s32)p0 != 0) {
        func_0209ae88(p0, p1, *(u32 *)p0);
    }
}

#pragma thumb reset
