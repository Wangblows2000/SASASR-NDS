/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02080c58();
s32 func_02080c6c();
s32 func_02080c70();

void func_02080c48(void) {
    func_02080c58();
    func_02080c6c();
    func_02080c70();
}

#pragma thumb reset
