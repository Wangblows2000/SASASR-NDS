/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120228[];
s32 func_0208e3c4();
void func_0207c5e0();

void func_0207c38c(void) {
    *(u8 *)((u8 *)*(u32 *)data_02120228 + 0x19) = 1;
    func_0208e3c4(*(u32 *)((u8 *)*(u32 *)data_02120228 + 0xc), (u32)func_0207c5e0, 1);
}

#pragma thumb reset
