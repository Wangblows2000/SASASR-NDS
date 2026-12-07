/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d8798();
s32 func_020d8220();

void func_020c9448(u8 *p0) {
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0x34))(*(u32 *)((u8 *)p0 + 0x38));
    if (t0 != 0) {
        func_020d8798(p0, 1);
        return;
    }
    func_020d8220(((u8 *)p0 + 0xc), 0xc0, 0x107, (u32)func_020c9448, p0);
}

#pragma thumb reset
