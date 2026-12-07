/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 func_020d86f4();
s32 func_020d6784();
s32 func_020c959c();
s32 func_020d647c();
s32 func_020d64e4();
s32 func_020d4d44();
s32 func_020d6560();
s32 func_01fffc70();

void func_020d8504(s32 p0) {
    s32 t0 = *(u16 *)0x2fffc40;
    if (t0 == 2) {
        func_020d86f4(t0, 0x2fffc40);
    }
    s32 t1 = func_020d6784();
    func_020c959c(((u32)(t1 << 0x10) >> 0x10));
    func_020d647c(0x40000);
    func_020d64e4(-1);
    func_020d4d44();
    *(u32 *)0x2fffc20 = p0;
    func_020d6560(0x10, 0x2fffc20);
    func_01fffc70();
}
