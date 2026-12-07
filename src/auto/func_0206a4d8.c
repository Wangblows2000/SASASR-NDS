/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140();
s32 func_0206c500();

void func_0206a4d8(s32 p0) {
    func_0206a140();
    func_0206a140(p0);
    func_0206c500(p0, 1);
}

#pragma thumb reset
