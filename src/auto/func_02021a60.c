/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02021a60(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x78))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x78));
}

#pragma thumb reset
