/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118670[];
void func_0204baf8();
s32 func_020ea574();

void func_0204bb08(void) {
    func_020ea574(data_02118670, 0x10, 0x18, (u32)func_0204baf8);
}

#pragma thumb reset
