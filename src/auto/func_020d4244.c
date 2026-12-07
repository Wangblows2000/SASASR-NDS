/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_021295f0[];
s32 func_020d86f4();
s32 func_020d41e0();
s32 func_020d8410();

void func_020d4244(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_021295f0 + 0x10) + 0x1320);
    s32 t2 = *(u32 *)((u8 *)data_021295f0 + 0x10);
    if (t1 == 0) {
        func_020d86f4(t1, t2);
    }
    func_020d41e0();
    func_020d8410(t0);
}

#pragma thumb reset
