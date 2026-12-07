/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212040c[];
s32 func_020a0d8c();
s32 func_0208ef54();

s32 func_0208ebf8(void) {
    s32 t0 = *(u32 *)((u8 *)data_0212040c + 0x4);
    if (t0 <= 0) {
        return 1;
    }
    func_020a0d8c(t0);
    s32 t1 = (*(u32 *)((u8 *)data_0212040c + 0x4) - 0x1);
    *(u32 *)((u8 *)data_0212040c + 0x4) = t1;
    if (t1 == 0) {
        func_0208ef54(t1);
    }
    return 1;
}

#pragma thumb reset
