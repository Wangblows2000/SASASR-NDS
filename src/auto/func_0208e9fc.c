/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210e9e4[];
s32 func_0208edc0();

void func_0208e9fc(void) {
    s32 t0 = *(u32 *)((u8 *)data_0210e9e4 + 0x8);
    if (t0 >= 0) {
        func_0208edc0(t0);
    }
    *(u32 *)data_0210e9e4 = 0;
}

#pragma thumb reset
