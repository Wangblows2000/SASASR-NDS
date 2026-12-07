/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e36e4();
extern u8 data_0212c8f4[];
s32 func_020e065c();

void func_020e0640(void) {
    func_020e36e4(1);
    *(u32 *)((u8 *)data_0212c8f4 + 0xc) = 1;
    func_020e065c(1);
}

#pragma thumb reset
