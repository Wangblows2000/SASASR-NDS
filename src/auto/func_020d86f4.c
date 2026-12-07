/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a94[];
s32 func_020d8710();

void func_020d86f4(void) {
    s32 t0 = *(u32 *)data_02129a94;
    if (t0 != 0) {
        *(u32 *)data_02129a94 = 0;
        ((s32 (*)())t0)(*(u32 *)((u8 *)data_02129a94 + 0x4), 0, t0);
    }
    func_020d8710();
}

#pragma thumb reset
