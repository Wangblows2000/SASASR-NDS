// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02081800();
s32 func_0207f294();
extern u8 data_021202e8[];
s32 func_020815d4();
s32 func_0207c864();
s32 func_0207c1b4();
s32 func_02089254();
void func_02081624();
s32 func_0207f11c();

void func_0208159c(void) {
    func_0207f294((u32)func_02081800);
    *(u8 *)data_021202e8 = 0;
    func_020815d4(data_021202e8, 0);
    func_0207c864(0x1c);
    func_0207c1b4(0);
    func_02089254(0xb);
    func_0207f11c((u32)func_02081624);
}

#pragma thumb reset
