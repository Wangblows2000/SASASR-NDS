/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212c480[];
s32 func_020e0510();

void func_020e04d4(void) {
    if (*(u32 *)((u8 *)data_0212c480 + 0x3c) != 0) {
        *(u32 *)((u8 *)data_0212c480 + 0x3c) = 0;
        func_020e0510(data_0212c480, 0);
    }
}

#pragma thumb reset
