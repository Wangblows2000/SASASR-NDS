/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02115168[];
s32 func_0203b23c();

s32 func_02008320(s32 p0) {
    func_0203b23c(*(u32 *)data_02115168);
    return (s32)p0;
}

#pragma thumb reset
