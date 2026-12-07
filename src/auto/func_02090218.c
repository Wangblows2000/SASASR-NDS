/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212043c[];
extern u8 data_0210ebac[];
s32 func_020a3280();
s32 func_020902a8();

s32 func_02090218(s32 p0) {
    s32 t0 = func_020a3280(*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x4), p0, data_0210ebac);
    func_020902a8();
    return t0;
}

#pragma thumb reset
