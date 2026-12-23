// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudTimeLimit.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "game/HUD/Hud.h"

#pragma thumb on

static inline u32 GetId(void) { return 0xc60fe87a; }

HudTimeLimit *HudTimeLimit_ctor(HudTimeLimit *p) {
    UiTextSource *sub;
    void *mgr;
    u32 id;
    s32 zero;
    p->base.vtable = (const struct HudElement_vtbl *)HudTimeLimit_vtable;
    sub = &p->textSource;
    sub->vtable = (void **)UiTextSource_vtable;
    sub->text = (u8 *)p + 0x14;
    id = GetId();
    mgr = ((u8 *)&gUiSceneManager);
    zero = 0;
    p->isActive = zero;
    p->uiObject = ((void * (*)(void *, u32))UiSceneManager_FindObject)(mgr, id);
    p->framesLeft = zero - 1;
    UiSceneManager_SetTextSource((s32)mgr, 0x522b6cb5, (s32)&p->textSource);
    UiSceneManager_JumpToLabel((s32)mgr, id, 0x76dbcf18, 1);
    UiSceneManager_HideObject((s32)mgr, id, 1);
    return p;
}

#pragma thumb reset
