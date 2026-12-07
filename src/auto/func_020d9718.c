/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129b64[];
s32 func_020d8410();

s32 func_020d9718(void) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)data_02129b64;
    if (t1 == 0) {
        func_020d8410(t0, data_02129b64);
        return 0;
    }
    s32 t2 = *(u32 *)t1;
    *(u32 *)data_02129b64 = t2;
    if (t2 == 0) {
        *(u32 *)((u8 *)data_02129b64 + 0x10) = 0;
    }
    func_020d8410(t0);
    return t1;
}

#pragma thumb reset
