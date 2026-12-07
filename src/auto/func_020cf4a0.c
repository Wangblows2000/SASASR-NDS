/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a80[];
s32 func_020d4cb8();
extern u8 data_021294e8[];
s32 func_020cfd4c();

void func_020cf4a0(void) {
    s32 t0 = *(u32 *)data_02113a80;
    if (t0 != -1) {
        func_020d4cb8(t0, -1);
    }
    func_020cfd4c(*(u32 *)data_021294e8);
    *(u32 *)data_021294e8 = 0;
}

#pragma thumb reset
