/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120364[];

void func_0208898c(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)data_02120364 + 0x4f5) = p0;
}

#pragma thumb reset
