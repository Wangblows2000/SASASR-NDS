/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996ac();
extern u8 data_021205fc[];
s32 func_020758ec();
s32 func_02097bd4();

void func_02094544(void) {
    func_020996ac(0);
    s32 t0 = *(u32 *)((u8 *)data_021205fc + 0xc);
    if (t0 != 0) {
        func_020758ec(4, t0, 0);
        *(u32 *)((u8 *)data_021205fc + 0xc) = 0;
    }
    func_02097bd4();
}

#pragma thumb reset
