/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020679e0();
extern u8 data_0210af7c[];

void func_020691c4(void) {
    func_020679e0();
    *(u32 *)data_0210af7c = 0;
}

#pragma thumb reset
