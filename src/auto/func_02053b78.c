/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118a40[];
s32 func_02038350();

void func_02053b78(void) {
    func_02038350(*(u32 *)((u8 *)data_02118a40 + 0x8));
}

#pragma thumb reset
