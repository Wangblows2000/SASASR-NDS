/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();
extern u8 data_02120364[];
s32 func_020d0b5c();
s32 func_02073f64();

void func_0208893c(void) {
    s32 t0 = func_0208d638(0x6f8, 0x20);
    *(u32 *)data_02120364 = t0;
    func_020d0b5c((t0 + 0x4f8), 0xa001);
    func_02073f64(*(u32 *)data_02120364);
}

#pragma thumb reset
