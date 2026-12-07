/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();
extern u8 data_021202ac[];
s32 func_0208cb28();

void func_0207f1e4(void) {
    s32 t0 = func_0208d638(0x64, 4);
    *(u32 *)data_021202ac = t0;
    s32 t1 = func_0208cb28(8, t0, 0xc);
    *(u32 *)((u8 *)*(u32 *)data_021202ac + 0x60) = t1;
}

#pragma thumb reset
