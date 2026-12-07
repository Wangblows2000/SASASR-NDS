/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113a80[];
s32 func_020d4cb8();
extern u8 data_02129504[];
s32 func_020cfa30();

void func_020cf5c8(void) {
    s32 t0 = *(u32 *)data_02113a80;
    if (t0 != -1) {
        func_020d4cb8(t0, -1);
    }
    func_020cfa30(*(u32 *)((u8 *)data_02129504 + 0x14));
    *(u32 *)((u8 *)data_02129504 + 0x1c) = 0;
    *(u32 *)((u8 *)data_02129504 + 0x18) = 0;
    *(u32 *)((u8 *)data_02129504 + 0x4) = 0;
    *(u32 *)((u8 *)data_02129504 + 0x14) = 0;
}

#pragma thumb reset
