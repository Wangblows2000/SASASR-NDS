/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212043c[];

s32 func_0208f950(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)data_0212043c + 0xc);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)t0 + 0x44) = p0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_0212043c + 0xc) + 0x48) = p1;
    return 1;
}

#pragma thumb reset
