/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02122150[];
s32 func_020d6d1c();
extern u8 data_02121dd8[];
s32 func_020d6da8();
s32 func_020d8410();

s32 func_020b91c0(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020d6d1c(data_02122150);
    if (t1 == 0) {
        if (*(u32 *)((u8 *)data_02121dd8 + 0x58) == 0) {
            *(u32 *)((u8 *)data_02121dd8 + 0x58) = 1;
            func_020d6da8(data_02122150, 1);
        }
    }
    func_020d8410(t0);
    return t1;
}

#pragma thumb reset
