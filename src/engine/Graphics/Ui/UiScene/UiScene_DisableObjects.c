// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" BOOL UiScene_DisableObjects(W20Scene *p) {
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].obj != 0) {
            p->f28[i].obj->v15();
        }
    }
    return TRUE;
}

#pragma thumb reset
