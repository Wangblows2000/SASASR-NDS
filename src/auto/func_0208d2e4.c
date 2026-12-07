/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203a0[];

void func_0208d2e4(s32 p0) {
    s32 t0 = *(u32 *)data_021203a0;
    if ((s32)p0 == (*(u32 *)data_021203a0 + 0x610)) {
        *(u8 *)((u8 *)t0 + 0x67c) = 1;
        return;
    }
    *(u8 *)((u8 *)t0 + 0x67d) = 1;
}

#pragma thumb reset
