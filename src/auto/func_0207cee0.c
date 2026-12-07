/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212027c[];
s32 func_0208c7f0();
void func_0207dd20();
s32 func_0208e3c4();

void func_0207cee0(void) {
    func_0208c7f0(*(u32 *)((u8 *)*(u32 *)data_0212027c + 0x114));
    func_0208e3c4(*(u32 *)((u8 *)*(u32 *)data_0212027c + 0x118), (u32)func_0207dd20);
}

#pragma thumb reset
