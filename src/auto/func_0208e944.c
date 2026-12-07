/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02075744();
s32 func_02075758();
extern u8 data_0210e9e4[];

void func_0208e944(void) {
    s32 t0 = func_02075744();
    if (t0 == 0) {
        func_02075758(6, 0xfffea048);
    }
    *(u32 *)data_0210e9e4 = 1;
}

#pragma thumb reset
