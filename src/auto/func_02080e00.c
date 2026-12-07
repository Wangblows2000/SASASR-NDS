/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02080e10();
s32 func_02080e38();
s32 func_02080e3c();

void func_02080e00(void) {
    func_02080e10();
    func_02080e38();
    func_02080e3c();
}

#pragma thumb reset
