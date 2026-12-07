/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120408[];

void func_0208e44c(s32 p0) {
    *(u32 *)data_02120408 = (((s32)p0 << 0x10) | (s32)p0);
}

#pragma thumb reset
