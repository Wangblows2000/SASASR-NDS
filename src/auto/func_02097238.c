/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_02097090();

s32 func_02097238(void) {
    s32 t0 = func_020996c0();
    *(u8 *)((u8 *)t0 + 0x18) = 0;
    s32 t1 = func_020996c0();
    *(u32 *)((u8 *)t1 + 0x5dc) = 0;
    s32 t2 = func_020996c0();
    *(u8 *)((u8 *)t2 + 0x629) = 0;
    func_02097090(1);
    return 0;
}

#pragma thumb reset
