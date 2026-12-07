/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120280[];
s32 func_0208c7f0();
void func_0207ea80();
s32 func_0208e3c4();

void func_0207e0f0(void) {
    func_0208c7f0(*(u32 *)((u8 *)*(u32 *)data_02120280 + 0x58));
    func_0208e3c4(*(u32 *)((u8 *)*(u32 *)data_02120280 + 0x5c), (u32)func_0207ea80);
}

#pragma thumb reset
