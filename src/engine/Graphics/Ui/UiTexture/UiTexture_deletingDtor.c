/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 UiTexture_vtable[];
s32 UiTexture_FreeVram();
s32 UiObject_dtorBase();
s32 _ZdlPv();

s32 UiTexture_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiTexture_vtable;
    UiTexture_FreeVram(p0, UiTexture_vtable);
    UiObject_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
