/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02090628();
s32 func_020a31b0();

s32 func_0208fc78(s32 p0, u8 *p1) {
    func_020a31b0(p0, *(u32 *)p1, 0, 0, (u32)func_02090628, 0);
    return 1;
}

#pragma thumb reset
