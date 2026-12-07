/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c85c();
s32 func_0206c950();
s32 func_0206c250();
s32 func_0206c8c0();

void func_0206b480(u8 *p0, s32 p1) {
    func_0206c85c();
    if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
        func_0206c950(p0);
    }
    func_0206c250(p0, p1);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x8) + *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc));
    func_0206c8c0(p0, t0);
}

#pragma thumb reset
