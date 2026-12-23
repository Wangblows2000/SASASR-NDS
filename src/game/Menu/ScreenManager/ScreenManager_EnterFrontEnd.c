#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0203b0dc {
    void *unk0;
    u8 unk4[0x18];
    u8 unk1c;
} UnkStruct_0203b0dc;

extern void Heap_Push(s32 id);
extern void Heap_Pop(void);
extern void *_Znwm(u32 size);
extern void *FrontEndScreen_ctor(void *p);
extern void *TextureSetupQueue_ctor(void *p);
extern void UiDrawLayer_SetDeferredSort(s32 a);
extern void Ui_InitRenderer(void);
extern void Display_EnableDualScreen(void *p);
extern void UiPackageManager_RegisterHandlers(void *p);
extern void ScreenManager_LoadGlobalUi(UnkStruct_0203b0dc *self);
extern void FrontEnd_ResetPlayers(void *p);
extern s32 gUiDevice;
extern void *gDisplay;
extern void *gTextureSetupQueue;
extern u8 gUiPackageManager[];
extern void *gFrontEnd;

void ScreenManager_EnterFrontEnd(UnkStruct_0203b0dc *self) {
    void *p;
    Heap_Push(2);
    p = _Znwm(8);
    if (p != 0) p = FrontEndScreen_ctor(p);
    self->unk0 = p;
    Heap_Pop();
    UiDrawLayer_SetDeferredSort(0);
    gUiDevice = -0x5a000;
    Ui_InitRenderer();
    Display_EnableDualScreen(gDisplay);
    Heap_Push(2);
    p = _Znwm(0x1c);
    if (p != 0) p = TextureSetupQueue_ctor(p);
    gTextureSetupQueue = p;
    Heap_Pop();
    Heap_Push(0);
    UiPackageManager_RegisterHandlers(gUiPackageManager);
    Heap_Pop();
    ScreenManager_LoadGlobalUi(self);
    if (gFrontEnd != 0) FrontEnd_ResetPlayers(gFrontEnd);
    self->unk1c = 1;
}

#pragma thumb reset
