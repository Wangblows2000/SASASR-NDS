/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dd40[];

void func_02075730(void) {
    if (*(u32 *)data_0211dd40 != 9) {
        *(u32 *)data_0211dd40 = 0;
        *(u32 *)((u8 *)data_0211dd40 + 0x4) = 0;
    }
}

#pragma thumb reset
