/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 fseek();

void rewind(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0xd) = 0;
    fseek(p0, 0, 0);
    *(u8 *)((u8 *)p0 + 0xd) = 0;
}

#pragma thumb reset
