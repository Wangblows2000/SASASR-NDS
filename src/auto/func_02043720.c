/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020c0738();
s32 func_020d8410();

s32 func_02043720(u8 *p0, s32 p1) {
    s32 t0 = func_020d83fc();
    *(u32 *)((u8 *)p0 + 0xc) = (*(u32 *)((u8 *)p0 + 0xc) + 0x1);
    s32 t1 = func_020c0738(*(u32 *)((u8 *)p0 + 0x8), p1, 0x20);
    func_020d8410(t0);
    return t1;
}

#pragma thumb reset
