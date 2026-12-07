/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206cfb8();
s32 func_0206c61c();

void func_0206cf48(s32 p0, u8 *p1, s32 p2) {
    s32 t0 = *(u32 *)p1;
    func_0206cfb8(*(u32 *)p1, (*(u32 *)*(u32 *)p1 + 0x1));
    func_0206c61c((*(u32 *)((u8 *)t0 + 0x8) + ((*(u32 *)t0 - 0x1) << 3)), p2);
}

#pragma thumb reset
