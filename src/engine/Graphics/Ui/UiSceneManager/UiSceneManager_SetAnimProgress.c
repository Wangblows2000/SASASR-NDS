// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/map.h>
#include <w20/scene.h>

extern "C" s32 UiObjectRegistry_SetAnimProgress(W20Registry *m, u32 key, s32 a, s32 b, s32 c);

extern "C" s32 UiSceneManager_SetAnimProgress(void *p, u32 key, s32 a, s32 b, s32 c) {
    return UiObjectRegistry_SetAnimProgress(&gUiObjects, key, a, b, c);
}

#pragma thumb reset
