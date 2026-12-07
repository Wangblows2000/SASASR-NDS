/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02065314(u8 *p0, s32 p1) {
    *(u32 *)p0 = ((s32)p1 | (1 & *(u32 *)p0));
}

#pragma thumb reset
