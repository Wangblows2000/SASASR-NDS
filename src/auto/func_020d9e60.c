/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b6a4[];
s32 func_020da130();

s32 func_020d9e60(u8 *p0) {
    if ((*(u16 *)((u8 *)data_0212b6a4 + 0x38) & 1) != 0) {
        return 1;
    }
    *(u16 *)p0 = *(u16 *)((u8 *)data_0212b6a4 + 0x8);
    *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)data_0212b6a4 + 0xa);
    s32 t0 = *(u16 *)((u8 *)data_0212b6a4 + 0xc);
    *(u16 *)((u8 *)p0 + 0x4) = t0;
    *(u16 *)((u8 *)p0 + 0x6) = *(u16 *)((u8 *)data_0212b6a4 + 0xe);
    func_020da130(p0, p0, t0);
    return 0;
}

#pragma thumb reset
