/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02021518();
s32 func_020208e0();
s32 func_020215d0();

void func_0202187c(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xace);
    if (t1 != 0) {
        func_02021518(p0, t1, 0xace, t0);
        return;
    }
    func_020208e0((t0 + 0x7b4), 6, (0xb - *(u32 *)((u8 *)t0 + 0xb58)), 1);
    func_020215d0(p0, 0);
}

#pragma thumb reset
