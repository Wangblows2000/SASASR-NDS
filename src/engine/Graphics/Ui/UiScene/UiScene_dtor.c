/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _ZdaPv();

s32 UiScene_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 != 0) {
        _ZdaPv(t0);
        *(u32 *)((u8 *)p0 + 0x28) = 0;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x10);
    if (t1 != 0) {
        _ZdaPv(t1);
        *(u32 *)((u8 *)p0 + 0x10) = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
