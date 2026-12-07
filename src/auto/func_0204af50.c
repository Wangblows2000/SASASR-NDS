/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204a364();
s32 func_0204aa80();
s32 func_0204ac28();
s32 func_0204b834();
s32 func_0204ac34();
s32 func_0204ac40();
extern u8 data_02118470[];
s32 func_02049368();

void func_0204af50(void) {
    func_0204a364(*(u32 *)data_02118478);
    func_0204aa80(*(u32 *)data_02118478);
    func_0204ac28(*(u32 *)data_02118478, 1);
    func_0204b834();
    s32 t0 = func_0204ac34(*(u32 *)data_02118478);
    if (t0 != 0) {
        func_0204ac40(*(u32 *)data_02118478);
    }
    func_02049368(*(u32 *)data_02118470);
}

#pragma thumb reset
