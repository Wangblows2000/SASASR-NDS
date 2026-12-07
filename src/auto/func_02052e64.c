/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015e10();
s32 func_0206c650();

void func_02052e64(s32 p0, s32 p1) {
    s32 t0 = func_02015e10(*(u32 *)data_027e0064);
    func_0206c650(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
