/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203c8[];
s32 func_020d752c();
s32 func_020cef90();
s32 func_020cefd0();

void func_0208dd8c(void) {
    func_020d752c(*(u32 *)data_021203c8, 0x800);
    func_020cef90(*(u32 *)data_021203c8, 0, ((u32)0x800 >> 1));
    func_020cefd0((*(u32 *)data_021203c8 + ((u32)0x800 >> 1)), 0, ((u32)0x800 >> 1));
}

#pragma thumb reset
