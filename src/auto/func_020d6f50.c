/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129708[];
s32 func_020d8410();

s32 func_020d6f50(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_02129708 + 0x28);
    *(u32 *)((u8 *)data_02129708 + 0x28) = p0;
    func_020d8410(t0, data_02129708);
    return t1;
}

#pragma thumb reset
