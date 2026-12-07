/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d752c();
s32 func_020e0394();

void func_020e0510(u8 *p0) {
    func_020d752c(p0, 0x4c);
    if (*(u32 *)((u8 *)p0 + 0x3c) == 1) {
        func_020e0394(p0);
        return;
    }
    func_020e0394(0);
}

#pragma thumb reset
