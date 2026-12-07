/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129b48[];
extern u8 data_02129b4c[];
s32 func_020d72a0();
s32 func_020d92f8();
s32 func_020d9774();

void func_020d92b0(void) {
    if (*(u32 *)data_02129b48 == 0) {
        *(u32 *)data_02129b48 = 1;
        func_020d72a0(data_02129b4c, 1);
        func_020d92f8();
        func_020d9774();
    }
}

#pragma thumb reset
