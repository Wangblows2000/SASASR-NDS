/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d70c4();
s32 func_020d76e8();
s32 func_020d77fc();
s32 func_020d7788();
s32 func_020d7808();
s32 func_020d7b40();

void func_020d76a0(void) {
    func_020d70c4();
    s32 t0 = func_020d76e8(2);
    func_020d77fc(2, t0);
    s32 t1 = func_020d7788(2);
    func_020d7808(2, t1);
    func_020d7b40(1, 0x2000000, 0x2a);
}

#pragma thumb reset
