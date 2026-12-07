/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02089298();
s32 func_02089254();
extern u8 data_021202ec[];
void func_02081a80();
s32 func_0207f11c();

void func_02081c0c(void) {
    func_02089298();
    func_02089254(7);
    *(u8 *)data_021202ec = 0;
    func_0207f11c((u32)func_02081a80, 0);
}

#pragma thumb reset
