/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5174();
s32 func_020c0710();
extern u8 data_021203a4[];
s32 func_020d86f4();

void func_0208d5c8(s32 p0) {
    func_020d5174(p0, 0, 0x40000);
    s32 t0 = func_020c0710(p0, 0x40000, 0);
    *(u32 *)data_021203a4 = t0;
    if (t0 == 0) {
        func_020d86f4(t0, data_021203a4);
    }
}

#pragma thumb reset
