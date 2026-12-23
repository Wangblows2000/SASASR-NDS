#include <nitro/types.h>
#include "engine/Graphics/Ui/UiHelp.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"

#pragma optimize_for_size on
#pragma thumb on
UnkStruct_func_02062f28 *UiHelp_ctor(UnkStruct_func_02062f28 *o, UnkStruct_func_02062f28_Res *res) {
    UnkStruct_func_02062f28_Sub *sub;
    ((void (*)(UnkStruct_func_02062f28 *, UnkStruct_func_02062f28_Res *))UiObject_ctor)(o, res);
    o->vtbl = UiHelp_vtable;
    o->fd0 = res;
    sub = res->f8;
    o->f11c = sub;
    o->f11c->f8 = UiKeyframeBank_FindTrack((UiKeyframeBank *)(res->fc + 0x2ac), sub->f0);
    sub = o->f11c;
    o->fd4 = sub->f8;
    o->f11c->fc = UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), sub->f4);
    o->fe4 = o->f11c->fc;
    o->mode = gUiCreateScreen;
    UiObject_InitState((UnkStruct_020632c8 *)o, res);
    return o;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiHelp_dtor(s32 p0) {
    UiObject_dtorBase((UiObject *)p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 UiHelp_deletingDtor(s32 p0) {
    UiObject_dtorBase((UiObject *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 UiHelp_GetSize(void) {
    return 0x120;
}

void UiHelp_AddToDrawList(void) {
}

void UiHelp_ResolveLinks(void) {
}

s32 UiHelp_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x10);
}

s32 UiHelp_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x11c);
}

s32 UiHelp_Draw(void) {
    return 1;
}

#pragma thumb reset

