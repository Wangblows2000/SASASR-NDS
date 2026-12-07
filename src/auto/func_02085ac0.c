/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6ec8();
s32 func_02085bfc();
s32 func_02085adc();
s32 func_02085b00();
s32 func_02085b04();

void func_02085ac0(void) {
    func_020d6ec8(0xa);
    func_02085bfc();
    func_02085adc();
    func_02085b00();
    func_02085b04();
}

#pragma thumb reset
