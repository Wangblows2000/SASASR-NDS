/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
extern u8 data_02120304[];
void func_02083428();
s32 func_0207f11c();

void func_02083a70(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)data_02120304 + 0x4);
        s32 t2 = *(u32 *)*(u32 *)((u8 *)*(u32 *)data_02120304 + 0x4);
        *(u32 *)t1 = (0xc1fffcff & *(u32 *)*(u32 *)((u8 *)*(u32 *)data_02120304 + 0x4));
        func_0207f11c((u32)func_02083428, t2, t1);
    }
}

#pragma thumb reset
