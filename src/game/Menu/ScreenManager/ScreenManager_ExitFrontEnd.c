// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0203b170_Obj {
    virtual void f0();
    virtual void f1();
};

struct UnkStruct_0203b170_Mgr {
    u8 unk0[0x8];
    void *unk8;
    u8 unkC[0x8];
    void *unk14;
};

struct UnkStruct_0203b170 {
    UnkStruct_0203b170_Obj *obj;
    u8 unk4[0x4];
    u32 unk8;
    u8 unkC[0xc];
    u32 unk18;
    u8 unk1c;
};

extern "C" {
extern u8 gUiSceneManager[];
extern u8 gUiPackageManager[];
extern u8 sCommonText[];
extern UnkStruct_0203b170_Mgr *gTextureSetupQueue;
extern void *gDisplay;
void UiSceneManager_UnloadScene(void *p, u32 hash);
void UiPackageManager_Unload(void *p, void *q);
void Heap_ResetTemp(void);
void Ui_ShutdownRenderer(void);
void _ZdaPv(void *p);
void _ZdlPv(void *p);
void Heap_Reset(s32 id);
void Display_Reset(void *p);
}

extern "C" void ScreenManager_ExitFrontEnd(UnkStruct_0203b170 *self) {
    self->unk1c = 0;
    UiSceneManager_UnloadScene(gUiSceneManager, 0x39a9538d);
    UiSceneManager_UnloadScene(gUiSceneManager, 0x887d7512);
    UiSceneManager_UnloadScene(gUiSceneManager, 0xdf93125b);
    UiPackageManager_Unload(gUiPackageManager, &self->unk18);
    UiPackageManager_Unload(gUiPackageManager, sCommonText);
    Heap_ResetTemp();
    if (self->obj != 0) self->obj->f1();
    self->unk8 = 0;
    Ui_ShutdownRenderer();
    if (gTextureSetupQueue != 0) {
        UnkStruct_0203b170_Mgr *m = gTextureSetupQueue;
        if (m != 0) {
            _ZdaPv(m->unk14);
            m->unk14 = 0;
            _ZdaPv(m->unk8);
            m->unk8 = 0;
            _ZdlPv(m);
        }
        gTextureSetupQueue = 0;
    }
    Heap_Reset(2);
    Display_Reset(gDisplay);
}

#pragma thumb reset
