/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];

void func_0208ad1c(u8 *p0) {
    *(u32 *)((u8 *)data_02120380 + 0x4) = p0;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x13a8) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x13ac) = 0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x13b0) = 0;
}

#pragma thumb reset
