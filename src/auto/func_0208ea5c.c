/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210e9e4[];

s32 func_0208ea5c(u8 *p0) {
    *(u32 *)p0 = *(u32 *)((u8 *)data_0210e9e4 + 0x6c);
    return *(u32 *)((u8 *)data_0210e9e4 + 0x68);
}

#pragma thumb reset
