/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118470[];
s32 func_020490ac();

void func_0204c5dc(s32 p0, u8 *p1) {
    func_020490ac(*(u32 *)data_02118470, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
