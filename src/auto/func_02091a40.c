/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad778();

s32 func_02091a40(void) {
    s32 t0 = func_020ad778();
    if (t0 != 0) {
        return *(u8 *)((u8 *)t0 + 0x1);
    }
    return 0xff;
}

#pragma thumb reset
