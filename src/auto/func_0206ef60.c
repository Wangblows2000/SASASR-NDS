/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();

s32 func_0206ef60(void) {
    s32 t0 = func_0206f1cc(1);
    return *(u8 *)(t0 + 0x23);
}

#pragma thumb reset
