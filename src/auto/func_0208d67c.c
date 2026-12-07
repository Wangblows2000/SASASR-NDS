/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d64c0();
extern u8 data_021203a4[];
s32 func_020c0758();
s32 func_020d649c();

void func_0208d67c(s32 p0) {
    s32 t0 = func_020d64c0(1);
    if ((s32)p0 != 0) {
        func_020c0758(*(u32 *)data_021203a4, p0);
        func_020d649c(t0);
    }
}

#pragma thumb reset
