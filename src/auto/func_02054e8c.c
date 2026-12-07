/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02037388();

void func_02054e8c(void) {
    s32 t0 = *(u32 *)data_027e0064;
    s32 v1 = 0;
    if (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x11c) == 0) {
        *(u8 *)((u8 *)t0 + 0x11c) = 1;
        v1 = 1;
    }
    func_02037388();
    if (v1 != 0) {
        *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x11c) = 0;
    }
}

#pragma thumb reset
