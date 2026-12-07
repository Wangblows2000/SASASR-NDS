/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129708[];

void func_020d6860(void) {
    *(u32 *)((u8 *)data_02129708 + 0x18) = (*(u32 *)((u8 *)data_02129708 + 0x18) + 0x1);
}

#pragma thumb reset
