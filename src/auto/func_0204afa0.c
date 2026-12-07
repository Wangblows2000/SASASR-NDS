/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118470[];
s32 func_02049068();
s32 func_0204b5c4();
s32 func_0204ba3c();
s32 func_0204b544();
s32 func_02049010();
s32 func_02038344();
s32 func_0203800c();

void func_0204afa0(void) {
    func_02049068(*(u32 *)data_02118470);
    func_0204b5c4();
    func_0204ba3c(3);
    func_0204b544();
    s32 t0 = *(u32 *)data_02118470;
    if (t0 != 0) {
        func_02049010(t0);
        func_02038344(t0);
    }
    func_0203800c(1);
}

#pragma thumb reset
