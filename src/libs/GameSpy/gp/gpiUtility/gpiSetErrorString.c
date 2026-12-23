/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strzcpy();

void gpiSetErrorString(u8 *p0, s32 p1) {
    strzcpy(*(u32 *)p0, p1, 0x100);
}

#pragma thumb reset
