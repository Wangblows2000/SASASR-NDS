/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];
s32 func_02031f28();
s32 func_0200dcf4();

void func_02020b2c(void) {
    s32 t0 = func_02031f28(*(u32 *)data_027e006c);
    s32 v1 = 1;
    if (t0 == 0) {
        v1 = 0;
    }
    func_0200dcf4(*(u32 *)((u8 *)*(u32 *)data_027e006c + 0x58), v1);
}

#pragma thumb reset
