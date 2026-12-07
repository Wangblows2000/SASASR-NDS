/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02107c5c[];

void func_0203b08c(u8 *p0) {
    *(u32 *)p0 = (u32)data_02107c5c;
}

#pragma thumb reset
