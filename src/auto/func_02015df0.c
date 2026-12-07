/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_02015df0(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x1410) == 0) {
        *(u8 *)((u8 *)p0 + 0x1412) = 1;
    }
}

#pragma thumb reset
