/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020da5e8();
s32 func_020ca58c();
s32 func_020d4d44();
s32 func_020d86f4();

void func_020ca530(void) {
    s32 t0 = ((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf);
    s32 t1 = *(u16 *)0x2ffffa8;
    if (t0 != 0) {
        func_020da5e8(t0, t1);
    }
    func_020ca58c(1, 1);
    func_020d4d44();
    func_020d86f4();
}

#pragma thumb reset
