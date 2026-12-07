/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021149f8[];
extern u8 data_02114f18[];
s32 func_02036e98();

void func_02018248(void) {
    s32 t0 = *(u8 *)((u8 *)data_021149f8 + 0x1);
    if (t0 != 0) {
        if (*(u8 *)data_021149f8 != 0) {
            s32 t1 = *(u32 *)data_02114f18;
            if (t1 != 0) {
                func_02036e98(t1, t0);
            }
        }
    }
}

#pragma thumb reset
