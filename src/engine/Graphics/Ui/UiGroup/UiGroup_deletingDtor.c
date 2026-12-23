/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 UiGroup_vtable[];
s32 _ZdaPv();
s32 UiObject_dtorBase();
s32 _ZdlPv();

s32 UiGroup_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiGroup_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x120);
    if (t0 != 0) {
        _ZdaPv(t0);
        *(u32 *)((u8 *)p0 + 0x120) = 0;
    }
    UiObject_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
