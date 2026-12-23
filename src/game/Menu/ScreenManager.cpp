// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Menu/ScreenManager.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiDrawLayer.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiPlatform.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Memory/Heap.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/FrontEndModel.h"
#include "game/Menu/FrontEndScene.h"
#include "game/Menu/FrontEndScreen.h"
#include "game/Menu/Screen.h"
#include "game/Menu/ScriptManager.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/TextureSetupQueue.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#include "local_hud.h"
#endif

typedef struct UnkStruct_02107c88 UnkStruct_02107c88;

struct UnkStruct_02107c88 {
    u32 v[8];
};

extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

UnkStruct_0203b0ac *ScreenManager_ctor(UnkStruct_0203b0ac *self) {
    OSOwnerInfo info;
    self->unk4 = 0;
    self->unk10 = -1;
    self->language = 1;
    self->unk8 = 0;
    self->unkC = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk0 = 0;
    OS_GetOwnerInfo(&info);
    self->language = info.language;
    return self;
}

void ScreenManager_EnterFrontEnd(UnkStruct_0203b0dc *self) {
    void *p;
    Heap_Push(2);
    p = _Znwm(8);
    if (p != 0) p = (void *)FrontEndScreen_ctor((u8 *)p);
    self->unk0 = p;
    Heap_Pop();
    UiDrawLayer_SetDeferredSort(0);
    (*(s32 *)&gUiDevice) = -0x5a000;
    Ui_InitRenderer();
    ((void (*)(void *))Display_EnableDualScreen)(gDisplay);
    Heap_Push(2);
    p = _Znwm(0x1c);
    if (p != 0) p = TextureSetupQueue_ctor((UnkStruct_0204a024 *)p);
    gTextureSetupQueue = (TextureSetupQueue *)p;
    Heap_Pop();
    Heap_Push(0);
    UiPackageManager_RegisterHandlers(gUiPackageManager);
    Heap_Pop();
    ScreenManager_LoadGlobalUi((ScreenManager *)self);
    if (gFrontEnd != 0) FrontEnd_ResetPlayers(gFrontEnd);
    self->unk1c = 1;
}

struct UnkStruct_0203b170_Obj {
    virtual void f0();
    virtual void f1();
};

struct UnkStruct_0203b170_ScreenManager_ExitFrontEnd {
    UnkStruct_0203b170_Obj *obj;
    u8 unk4[0x4];
    u32 unk8;
    u8 unkC[0xc];
    u32 unk18;
    u8 unk1c;
};

extern "C" {
}

extern "C" void ScreenManager_ExitFrontEnd(UnkStruct_0203b170_ScreenManager_ExitFrontEnd *self) {
    self->unk1c = 0;
    UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0x39a9538d);
    UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0x887d7512);
    UiSceneManager_UnloadScene(((u8 *)&gUiSceneManager), 0xdf93125b);
    UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)&self->unk18);
    UiPackageManager_Unload(gUiPackageManager, (UnkRes_02065740 **)sCommonText);
    Heap_ResetTemp();
    if (self->obj != 0) self->obj->f1();
    self->unk8 = 0;
    Ui_ShutdownRenderer();
    if (gTextureSetupQueue != 0) {
        FrontEndModel *m = (FrontEndModel *)gTextureSetupQueue;
        if (m != 0) {
            _ZdaPv((void *)m->position.current.z);
            m->position.current.z = 0;
            _ZdaPv((void *)m->position.step.z);
            m->position.step.z = 0;
            _ZdlPv(m);
        }
        gTextureSetupQueue = 0;
    }
    Heap_Reset(2);
    Display_Reset(gDisplay);
}

void ScreenManager_EnableUi(void) {
    *(u32 *)((u8 *)&gUiDevice) = -20480;
    *(u8 *)gDisplaySwapped = 1;
    *(u8 *)((u8 *)&gDisplayState) = 1;
    ((s32 (*)(...))UiDrawLayer_SetDeferredSort)(1, ((u8 *)&gDisplayState));
}

void ScreenManager_DisableUi(void) {
    *(u8 *)((u8 *)&gDisplayState) = 0;
}

void ScreenManager_Update(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0xc) != 0) {
        *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p0 + (*(u32 *)((u8 *)p0 + 0x10) << 2));
    }
    if (*(u8 *)gDisplaySwapped != 0) {
        UiSceneManager_Update((UiSceneManager *)((u8 *)&gUiSceneManager));
#ifdef PLATFORM_DC
        LocalHud_UpdateScene();
#endif
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0xc) != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            *(u8 *)((u8 *)p0 + 0xc) = 0;
        }
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc))(*(u32 *)((u8 *)p0 + 0x8), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x8) + 0xc));
    }
    UiPackageManager_FinishLoad(gUiPackageManager, (UnkRes_020655c8 *)*(u32 *)((u8 *)p0 + 0x18));
    ScriptManager_UpdateAssetLoad();
}

void ScreenManager_Draw(u8 *p0, s32 p1) {
#ifdef PLATFORM_DC
    dc_ui_begin(0, 0);
    if (*(u8 *)((u8 *)&gDisplayState) != 0 && ((ScreenManager *)p0)->isActive) {
        /* Menus: both screens in every frame, on one picture. */
        s32 first = dc_ui_first_list();
        for (s32 i = 0; i < 2; i++) {
            dc_ui_begin(first ^ i, 1);
            UiSceneManager_Draw((s32)((u8 *)&gUiSceneManager), first ^ i);
        }
        dc_ui_begin(0, 0);
    } else
#endif
    if (*(u8 *)((u8 *)&gDisplayState) != 0) {
        s32 v0 = 0;
        if (*(u8 *)gDisplaySwapped == 0) {
            v0 = 1;
        }
#ifdef PLATFORM_DC
        if (!LocalHud_DrawScenes(v0))
#endif
        UiSceneManager_Draw((s32)((u8 *)&gUiSceneManager), v0);
    }
    if ((s32)p1 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
        if (t1 != 0) {
            ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x10))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x10));
        }
    }
}

#pragma thumb reset

struct UnkObj_0203b2e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

#pragma thumb on
extern "C" void ScreenManager_SetScreen(ScreenManager *p, s32 i)
{
    UnkObj_0203b2e0 *o = (UnkObj_0203b2e0 *)p->screens[i];
    p->current = (Screen *)o;
    o->v2();
}

void ScreenManager_ExitScreen(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x14))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x14));
    }
}

void ScreenManager_LoadGlobalUi(ScreenManager *p)
{
    Heap_Push(2);
    {
        NameTable_0203b304 t = kLanguageSuffixes;
        (*(void * *)sCommonText) = UiPackageManager_Load((const char *)gUiPackageManager, data_02107ca8, t.names[p->language]);
    }
    ((void (*)(void *, void *))UiPackageManager_FinishLoad)(gUiPackageManager, (*(void * *)sCommonText));
    UiSceneManager_LoadScene((UnkMgr_02064a0c *)((u8 *)&gUiSceneManager), 0xdf93125b, 1, 0);
    {
        NameTable_0203b304 t = kLanguageSuffixes;
        p->uiPackage = UiPackageManager_Load((const char *)gUiPackageManager, data_02107cd8, t.names[p->language]);
    }
    ((void (*)(void *, void *))UiPackageManager_FinishLoad)(gUiPackageManager, p->uiPackage);
    UiSceneManager_LoadScene((UnkMgr_02064a0c *)((u8 *)&gUiSceneManager), 0x39a9538d, 1, 0);
    UiSceneManager_LoadScene((UnkMgr_02064a0c *)((u8 *)&gUiSceneManager), 0x887d7512, 1, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x38be4a20, 1);
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x8aaa2149, 1);
    Heap_Pop();
}

void ScreenManager_DebugPrint(void) {
}

void ScreenManager_DebugPrintColour(void) {
}

u32 ScreenManager_GetLanguageSuffix(ScreenManager *self) {
    UnkStruct_02107c88 t = (*(const UnkStruct_02107c88 *)&kLanguageSuffixes);
    return t.v[self->language];
}

#pragma thumb reset

