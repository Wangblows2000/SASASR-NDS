/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a074();
s32 func_02089254();
s32 func_0208a04c();
extern u8 data_0212030c[];
s32 func_020881c0();
void func_02085540();
s32 func_0207f11c();

void func_02085510(void) {
    s32 t0 = func_0208a074();
    if (t0 == 0) {
        func_02089254(6);
        func_0208a04c();
        func_020881c0(*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212030c + 0x8) + 0xc));
        func_0207f11c((u32)func_02085540);
    }
}

#pragma thumb reset
