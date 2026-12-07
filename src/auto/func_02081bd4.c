// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02081a28();
s32 func_02081a4c();
s32 func_02081a50();
extern u8 data_021202ec[];
s32 func_02089298();
void func_02081a80();
s32 func_0207f11c();

void func_02081bd4(void) {
    func_02081a28();
    func_02081a4c();
    func_02081a50();
    *(u16 *)((u8 *)data_021202ec + 0x2) = (*(u16 *)((u8 *)data_021202ec + 0x2) + 0x1);
    s32 t0 = *(u16 *)((u8 *)data_021202ec + 0x2);
    if ((u32)t0 >= (u32)0x438) {
        func_02089298(0x438, t0);
        func_0207f11c((u32)func_02081a80);
    }
}

#pragma thumb reset
