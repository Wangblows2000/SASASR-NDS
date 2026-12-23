// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/base.h>

extern "C" {
extern u8 gUiSceneManager[];
void *UiSceneManager_FindDrawLayer(void *t, u32 key);
}

struct UnkStruct_020633d8 : W19Base {
    u8 pad4[0xe8];
    void *fec;
    u32 ff0;
};

#pragma thumb on
extern "C" void UiObject_Init(UnkStruct_020633d8 *o) {
    o->fec = UiSceneManager_FindDrawLayer(gUiSceneManager, o->ff0);
    o->Reset();
    o->Apply();
}
#pragma thumb reset
