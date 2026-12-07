/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02037fe0();
s32 func_0203803c();
s32 func_020c0710();
s32 func_02037ff8();

s32 func_02043640(u8 *p0, s32 p1) {
    func_02037fe0(0);
    s32 t0 = func_0203803c(3, p1);
    *(u32 *)p0 = t0;
    s32 t1 = func_020c0710(t0, p1, 0);
    *(u32 *)((u8 *)p0 + 0x4) = t1;
    func_02037ff8();
    return (s32)p0;
}

#pragma thumb reset
