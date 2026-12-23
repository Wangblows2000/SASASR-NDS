// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *UiSceneManager_FindScene(void *, const u32 *);
extern "C" s32 UiScene_GetString(W20Scene *, s32);

extern "C" s32 UiSceneManager_GetString(void *p, u32 key, s32 a) {
    W20Scene *s = UiSceneManager_FindScene(p, &key);
    if (s != 0) {
        return UiScene_GetString(s, a);
    }
    return 0;
}

#pragma thumb reset
