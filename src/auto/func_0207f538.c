/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();
extern u8 data_021202b4[];
void func_0207f62c();
void func_0207f64c();
void func_0207f640();
s32 func_0207bfd0();
s32 func_020d86f4();
s32 func_020d6ec8();

void func_0207f538(void) {
    s32 t0 = func_0208d638(0xc, -4);
    *(u32 *)data_021202b4 = t0;
    s32 t1 = func_0207bfd0(0xf, 0x40, (u32)func_0207f62c, (u32)func_0207f640, (u32)func_0207f64c, 0x800);
    if (t1 != 1) {
        func_020d86f4();
    }
    func_020d6ec8(0xa);
}

#pragma thumb reset
