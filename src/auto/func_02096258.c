/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_02097da8();
s32 func_02097d54();

void func_02096258(s32 p0) {
    s32 t0 = func_020996c0();
    if (*(u8 *)((u8 *)t0 + 0x15) == 0) {
        func_02097da8(p0);
        return;
    }
    func_02097d54(p0);
}

#pragma thumb reset
