/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015db4();

void func_02052db8(s32 p0, u8 *p1) {
    func_02015db4(*(u32 *)data_027e0064, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
