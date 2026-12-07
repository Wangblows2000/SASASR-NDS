/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118ba8[];
s32 func_0205f040();

void func_0204bb84(s32 p0, u8 *p1) {
    func_0205f040(*(u32 *)data_02118ba8, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
