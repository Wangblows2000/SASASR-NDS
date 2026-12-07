/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b84();

void func_02055bd4(s32 p0, u8 *p1) {
    func_02064b84(data_02118c0c, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 1);
}

#pragma thumb reset
