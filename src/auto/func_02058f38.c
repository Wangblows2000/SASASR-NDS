/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02058f38(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
}

#pragma thumb reset
