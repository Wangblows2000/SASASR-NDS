/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d8650();
s32 func_020be374();
s32 func_020d72bc();
s32 func_020d72f8();
s32 func_020d6ec8();

s32 func_02072278(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x1130) == 1) {
        func_020d8650(((u8 *)p0 + 0x1a10));
        func_020be374(((u8 *)p0 + 0x1a10), 0x20);
    }
    func_020d72bc(((u8 *)p0 + 0x1c34));
    if (*(u32 *)((u8 *)p0 + 0x1c4c) == 1) {
        func_020d72f8(((u8 *)p0 + 0x1c34));
        return 0;
    }
    func_020d72f8(((u8 *)p0 + 0x1c34));
    func_020d6ec8(0xa);
    return 1;
}

#pragma thumb reset
