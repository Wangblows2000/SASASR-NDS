/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212043c[];

s32 func_02090744(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x20);
}

#pragma thumb reset
