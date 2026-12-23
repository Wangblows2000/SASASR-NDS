// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" W20Scene *UiSceneManager_FindScene(void *, const u32 *);
extern "C" void UiScene_ReplaceFont(W20Scene *, s32, s32);

extern "C" void UiSceneManager_ReplaceFont(void *p, u32 key, s32 a, s32 b) {
    W20Scene *s = UiSceneManager_FindScene(p, &key);
    if (s != 0) {
        UiScene_ReplaceFont(s, a, b);
    }
}

#pragma thumb reset
