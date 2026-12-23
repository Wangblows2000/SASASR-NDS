/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void gpiProfileMapCallback(s32 p0, u8 *p1) {
    ((s32 (*)())*(u32 *)((u8 *)p1 + 0x4))(*(u32 *)p1, p0, *(u32 *)((u8 *)p1 + 0x8));
}

#pragma thumb reset
