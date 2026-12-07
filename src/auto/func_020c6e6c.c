/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d90bc();
s32 func_020dab78();
s32 func_020dab90();

void func_020c6e6c(u8 *p0) {
    func_020d90bc(*(u32 *)((u8 *)p0 + 0x4c), 0, (1 << *(u32 *)((u8 *)p0 + 0x48)), 0);
    if (((s32)(*(u32 *)((u8 *)p0 + 0x2c) << 0x1e) >> 0x1f) == 0) {
        func_020dab78(((u8 *)p0 + 0x8));
        func_020dab90(((u8 *)p0 + 0x18));
        *(u32 *)((u8 *)p0 + 0x2c) = (2 | *(u32 *)((u8 *)p0 + 0x2c));
    }
}

#pragma thumb reset
