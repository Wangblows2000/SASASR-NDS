// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" void UiScene_SetVisible(W20Scene *p, s32 a) {
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        p->f28[i].obj = UiObjectRegistry_Find(&gUiObjects, *p->f28[i].key);
        if (p->f28[i].obj != 0) {
            if (a) {
                p->f28[i].obj->v24();
            } else {
                p->f28[i].obj->v25();
            }
        }
    }
}

#pragma thumb reset
