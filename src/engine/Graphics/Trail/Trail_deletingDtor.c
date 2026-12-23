/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 Trail_vtable[];
extern u8 gAssetCache[];
s32 AssetCache_Release();
extern u8 Drawable_vtable[];
extern u8 gRenderList[];
s32 RenderList_Remove();
s32 _ZdlPv();

s32 Trail_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Trail_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1b0);
    if (t0 != 0) {
        AssetCache_Release(*(u32 *)gAssetCache, t0);
    }
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove(*(u32 *)gRenderList, p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
