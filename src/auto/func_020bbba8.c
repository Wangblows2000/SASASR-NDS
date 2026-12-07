/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121dd8[];
s32 func_020bbb54();
s32 func_020b8f88();

void func_020bbba8(void) {
    ((s32 (*)())*(u32 *)((u8 *)data_02121dd8 + 0x28))(*(u32 *)((u8 *)data_02121dd8 + 0x28));
    s32 t0 = *(u32 *)((u8 *)data_02121dd8 + 0x50);
    if (t0 != 0) {
        s32 t1 = func_020bbb54(t0);
        if (t1 == 0) {
            func_020b8f88(4);
        }
    }
}

#pragma thumb reset
