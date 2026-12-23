// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *UiSceneManager_FindScene(void *, const u32 *);
extern "C" void *UiObjectRegistry_FindText(W20Registry *, u32);
extern "C" s32 UiText_SetStringFromPackage(void *, s32, u32);

extern "C" s32 UiSceneManager_SetTextFromScene(void *p, u32 key, s32 a, u32 key2) {
    void *o = UiObjectRegistry_FindText(&gUiObjects, key);
    W20Scene *s = UiSceneManager_FindScene(p, &key2);
    if (s != 0 && o != 0) {
        return UiText_SetStringFromPackage(o, a, s->f30);
    }
    return 0;
}

#pragma thumb reset
