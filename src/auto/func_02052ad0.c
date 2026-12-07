/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015968();

void func_02052ad0(s32 p0, u8 *p1) {
    func_02015968(((*(u32 *)data_027e0064 + 0x10) + (*(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x1484) * 0x18)), *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
