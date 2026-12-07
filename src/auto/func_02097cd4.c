/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020999c4();

s32 func_02097cd4(void) {
    s32 t0 = func_020999c4();
    if (t0 == 0) {
        return 0xff;
    }
    return *(u8 *)((u8 *)t0 + 0x16);
}

#pragma thumb reset
