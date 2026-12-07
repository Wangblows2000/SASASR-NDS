/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129524[];
s32 func_020d00b8();

void func_020d017c(void) {
    func_020d00b8(*(u16 *)((u8 *)data_02129524 + 0x14));
}

#pragma thumb reset
