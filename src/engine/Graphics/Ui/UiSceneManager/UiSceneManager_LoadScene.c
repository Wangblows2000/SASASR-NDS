// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

struct UnkMgr_02064a0c {
    u8 pad0[0x3c];
    u32 f3c;
};

extern "C" BOOL UiSceneManager_IsSceneLoaded(UnkMgr_02064a0c *, u32);
extern "C" W20Scene *UiSceneManager_FindScene(UnkMgr_02064a0c *, const u32 *);
extern "C" void UiScene_CreateObjects(W20Scene *, s32);
extern "C" void UiScene_SetVisible(W20Scene *, s32);

extern "C" BOOL UiSceneManager_LoadScene(UnkMgr_02064a0c *p, u32 key, s32 a, s32 b) {
    W20Scene *s;
    if (UiSceneManager_IsSceneLoaded(p, key)) {
        return TRUE;
    }
    s = UiSceneManager_FindScene(p, &key);
    if (s != 0) {
        UiScene_CreateObjects(s, b);
        UiScene_SetVisible(s, a);
        p->f3c = 0;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
