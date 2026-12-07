/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_0212954c[];
s32 func_020d8410();

void func_020d2fe0(s32 p0, s32 p1) {
    s32 t0 = func_020d83fc();
    *(u32 *)((u8 *)data_0212954c + 0x14) = p0;
    *(u32 *)((u8 *)data_0212954c + 0x10) = p1;
    func_020d8410(t0, data_0212954c);
}

#pragma thumb reset
