/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f1cc();
s32 func_02072dd8();
s32 func_0206f268();

s32 func_02070ec4(void) {
    func_0206f1cc(8);
    s32 t0 = func_02072dd8();
    if (t0 != 0) {
        func_0206f268(3);
        return 0x11;
    }
    return 0xe;
}

#pragma thumb reset
