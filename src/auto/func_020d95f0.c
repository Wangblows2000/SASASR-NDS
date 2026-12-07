/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02129b64[];
s32 func_020d8410();

s32 func_020d95f0(void) {
    s32 t0 = func_020d83fc();
    s32 v1;
    if (*(u32 *)((u8 *)data_02129b64 + 0x8) == 0) {
        v1 = *(u32 *)((u8 *)data_02129b64 + 0x4);
    } else {
        v1 = *(u32 *)((u8 *)data_02129b64 + 0x20);
    }
    func_020d8410(t0);
    return v1;
}

#pragma thumb reset
