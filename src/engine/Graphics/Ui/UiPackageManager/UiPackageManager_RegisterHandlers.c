// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkHandler_02065868 {
    void *vt;
};

struct UnkIter_02065868 {
    void *node;
};

struct UnkMap_02065868 {
    u32 f0;
};

extern UnkMap_02065868 gUiResourceHandlers;
extern u8 UiKeyframeHandler_vtable[];
extern u8 UiSceneHandler_vtable[];
extern u8 UiObjectDefHandler_vtable[];
extern u8 UiFontHandler_vtable[];
extern u8 UiStringHandler_vtable[];
extern u8 UiTextureHandler_vtable[];

extern "C" void Heap_Push(s32);
extern "C" void Heap_Pop(void);
extern "C" void *_Znwm(u32 size);
extern "C" void UiResourceHandlerMap_FindForRegister(UnkIter_02065868 *out, UnkMap_02065868 *m, const u32 *key);
extern "C" void UiResourceHandlerMap_EndForRegister(UnkIter_02065868 *out, UnkMap_02065868 *m);
extern "C" UnkHandler_02065868 **UiResourceHandlerMap_GetOrInsert(UnkMap_02065868 *m, const u32 *key);

#pragma always_inline on
static inline void Reg_02065868(UnkMap_02065868 *m, u32 key, void *vt) {
    UnkIter_02065868 it;
    UnkIter_02065868 end;
    u32 k = key;
    Heap_Push(0);
    UiResourceHandlerMap_FindForRegister(&it, m, &k);
    UiResourceHandlerMap_EndForRegister(&end, m);
    if (it.node == end.node) {
        UnkHandler_02065868 *h = (UnkHandler_02065868 *)_Znwm(4);
        if (h != 0) {
            h->vt = vt;
        }
        *UiResourceHandlerMap_GetOrInsert(&gUiResourceHandlers, &k) = h;
    }
    Heap_Pop();
}

extern "C" void UiPackageManager_RegisterHandlers(u8 *done) {
    UnkMap_02065868 *m = &gUiResourceHandlers;
    if (*done != 0) {
        return;
    }
    Heap_Push(0);
    Reg_02065868(m, 0x4d52464b, UiKeyframeHandler_vtable);
    Reg_02065868(m, 0x454e4353, UiSceneHandler_vtable);
    Reg_02065868(m, 0x534a424f, UiObjectDefHandler_vtable);
    Reg_02065868(m, 0x544e4f46, UiFontHandler_vtable);
    Reg_02065868(m, 0x54584554, UiStringHandler_vtable);
    Reg_02065868(m, 0x58455450, UiTextureHandler_vtable);
    Heap_Pop();
    *done = 1;
}

#pragma thumb reset
