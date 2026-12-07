/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c5724();
void func_020c590c();

void func_020c45bc(u8 *p0, s32 p1) {
    func_020c5724(p1, p0);
    *(u32 *)((u8 *)p0 + 0x4) = (u32)func_020c590c;
}

#pragma thumb reset
