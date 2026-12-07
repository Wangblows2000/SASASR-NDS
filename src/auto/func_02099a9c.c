/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020999c4();
s32 func_02099978();
s32 func_02091a04();

s32 func_02099a9c(void) {
    s32 t0 = func_020999c4();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_02099978(t0);
    if (t0 == t1) {
        return 0;
    }
    s32 t2 = func_02091a04(*(u8 *)((u8 *)t0 + 0x16));
    if (t2 == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
