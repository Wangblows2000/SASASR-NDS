// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *UiSceneManager_FindScene(void *, const u32 *);
extern "C" BOOL UiScene_DisableObjects(W20Scene *);

extern "C" BOOL UiSceneManager_DisableScene(void *p, u32 key) {
    W20Scene *s = UiSceneManager_FindScene(p, &key);
    if (s != 0) {
        return UiScene_DisableObjects(s);
    }
    return FALSE;
}

#pragma thumb reset
