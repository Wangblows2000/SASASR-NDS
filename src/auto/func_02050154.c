/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118478[];
s32 func_0204a4f4();

void func_02050154(s32 p0, u8 *p1) {
    func_0204a4f4(*(u32 *)data_02118478, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
