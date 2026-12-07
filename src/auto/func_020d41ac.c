/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021295f0[];
s32 func_020deba4();
s32 func_020d44fc();

s32 func_020d41ac(void) {
    s32 t0 = func_020deba4(*(u32 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0xc) + 0x508), *(u32 *)((u8 *)data_021295f0 + 0xc));
    func_020d44fc(1, t0);
    s32 v1 = t0;
    if (t0 == 2) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
