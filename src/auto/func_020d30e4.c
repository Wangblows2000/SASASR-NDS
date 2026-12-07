/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d3150();
s32 func_020de624();
s32 func_020d44fc();
extern u8 data_02113c58[];
s32 func_020dfd64();

void func_020d30e4(void) {
    s32 t0 = func_020de624((u32)func_020d3150);
    func_020d44fc(0x80, t0);
    s32 t1 = func_020dfd64((u32)func_020d3150, *(u16 *)((u8 *)data_02113c58 + 0x4), *(u16 *)((u8 *)data_02113c58 + 0x2), *(u16 *)((u8 *)data_02113c58 + 0x6), *(u16 *)data_02113c58);
    func_020d44fc(0x1d, t1);
}

#pragma thumb reset
