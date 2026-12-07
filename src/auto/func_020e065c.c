/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212c8f4[];
s32 func_020ea2bc();
s32 func_020e0684();

void func_020e065c(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_0212c8f4 + 0xc);
    if (t0 == 0) {
        func_020ea2bc(t0);
        s32 t1 = *(u32 *)((u8 *)data_0212c8f4 + 0x4);
        if (t1 != 0) {
            ((s32 (*)())t1)(t1);
            *(u32 *)((u8 *)data_0212c8f4 + 0x4) = 0;
        }
    }
    func_020e0684(p0);
}

#pragma thumb reset
