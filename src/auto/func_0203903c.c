/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d012c();
s32 func_0203d9dc();
s32 func_020d016c();
s32 func_020d013c();
s32 func_0203f4f4();
s32 func_020d017c();
s32 func_0203fe5c();
s32 func_0203e9a4();

void func_0203903c(void) {
    s32 t0 = func_020d012c();
    func_0203d9dc(1, t0);
    s32 t1 = func_020d016c();
    func_0203d9dc(2, t1);
    s32 t2 = func_020d013c();
    func_0203f4f4(1, t2);
    s32 t3 = func_020d017c();
    func_0203f4f4(2, t3);
    func_0203fe5c(1, 1);
    func_0203fe5c(2, 1);
    func_0203e9a4();
}

#pragma thumb reset
