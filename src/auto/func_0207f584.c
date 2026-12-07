/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c0b8();
s32 func_020d86f4();
extern u8 data_021202b4[];
s32 func_0208d650();

void func_0207f584(void) {
    s32 t0 = func_0207c0b8();
    if (t0 != 1) {
        func_020d86f4();
    }
    func_0208d650(data_021202b4);
}

#pragma thumb reset
