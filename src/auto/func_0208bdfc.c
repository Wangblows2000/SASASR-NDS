/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120388[];
s32 func_0208a570();

void func_0208bdfc(void) {
    func_0208a570(*(u32 *)((u8 *)*(u32 *)data_02120388 + 0xac8), *(u16 *)((u8 *)*(u32 *)data_02120388 + 0x648), *(u32 *)data_02120388);
}

#pragma thumb reset
