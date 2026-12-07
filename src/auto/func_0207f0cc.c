/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce360();
s32 func_0208e228();
s32 func_020daa50();
s32 func_0208d6f8();
s32 func_0208dc58();
s32 func_02089234();
s32 func_0208c6ac();
s32 func_0208ddbc();
s32 func_0208ce60();
s32 func_0208cbfc();
s32 func_0208c404();
s32 func_0208e2cc();
s32 func_0208d5f4();
s32 func_0208e0fc();

void func_0207f0cc(void) {
    func_020ce360();
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0xfffeffff & t0);
    func_0208e228((0xfffeffff & t0), t0, 0x4001000);
    func_020daa50(1);
    func_0208d6f8();
    func_0208dc58();
    func_02089234();
    func_0208c6ac();
    func_0208ddbc();
    func_0208ce60();
    func_0208cbfc();
    func_0208c404();
    func_0208e2cc();
    func_0208d5f4();
    func_0208e0fc();
}

#pragma thumb reset
