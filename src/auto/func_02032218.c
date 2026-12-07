/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];
s32 func_02030dc8();

s32 func_02032218(s32 p0) {
    func_02030dc8(*(u32 *)data_027e006c, ((u8 *)p0 + 0x4), *(u8 *)((u8 *)p0 + 0x50));
    return 0;
}

#pragma thumb reset
