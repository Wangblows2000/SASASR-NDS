/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d638();
extern u8 data_0212039c[];
s32 func_020ce510();

void func_0208cbcc(void) {
    s32 t0 = func_0208d638(0x18, 4);
    *(u32 *)data_0212039c = t0;
    func_020ce510(0x4000050, 0x3f, 0x10);
    func_020ce510(0x4001050, 0x3f, 0x10);
}

#pragma thumb reset
