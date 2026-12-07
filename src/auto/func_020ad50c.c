/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad70c();
s32 func_020aeda4();

void func_020ad50c(s32 p0) {
    func_020ad70c();
    func_020aeda4(p0);
}

#pragma thumb reset
