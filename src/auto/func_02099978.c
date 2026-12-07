/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_020999c4();

void func_02099978(void) {
    s32 t0 = func_020996c0();
    func_020999c4(*(u32 *)((u8 *)t0 + 0x678), 0x678);
}

#pragma thumb reset
