/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d64c0();
extern u8 data_021203a4[];
s32 func_020c0738();
s32 func_020d86f4();
s32 func_020d649c();

s32 func_0208d608(s32 p0, s32 p1) {
    s32 t0 = func_020d64c0(1);
    s32 t1 = func_020c0738(*(u32 *)data_021203a4, p0, p1);
    if (t1 == 0) {
        func_020d86f4();
    }
    func_020d649c(t0);
    return t1;
}

#pragma thumb reset
