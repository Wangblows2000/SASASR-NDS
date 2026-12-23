/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 Drawable_vtable[];
extern u8 gRenderList[];
s32 RenderList_Remove();
s32 _ZdlPv();

s32 FireworkQuad_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove(*(u32 *)gRenderList, p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
