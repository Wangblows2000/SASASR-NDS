/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020cc460();
void func_0208c4cc();
s32 func_020ca314();

s32 func_0208c498(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_020cc460();
    func_020ca314(-1, ((s32)p2 + t0), p1, p3, (u32)func_0208c4cc, p0, 1);
    return 0x100;
}

#pragma thumb reset
