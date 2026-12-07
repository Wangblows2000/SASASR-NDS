/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02071bc0();
s32 func_02071b3c();
extern u8 data_02120450[];

void func_020909f0(void) {
    s32 t0 = func_02071bc0();
    if (t0 == 0) {
        func_02071b3c();
    }
    *(u32 *)data_02120450 = 0;
}

#pragma thumb reset
