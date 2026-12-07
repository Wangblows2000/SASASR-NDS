/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02058e4c(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u16 *)((u8 *)p0 + 0x84) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    *(u16 *)((u8 *)p0 + 0x88) = 0;
    *(u16 *)((u8 *)p0 + 0x86) = 0;
}

#pragma thumb reset
