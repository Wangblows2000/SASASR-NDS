/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121dd8[];
s32 func_020d6df0();
s32 func_020d6ec8();

void func_020b9028(void) {
    s32 t0 = *(u32 *)((u8 *)data_02121dd8 + 0x24);
    if (t0 == 0) {
        func_020d6df0(t0);
        return;
    }
    func_020d6ec8();
}

#pragma thumb reset
