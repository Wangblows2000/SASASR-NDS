// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" void UiObjectRegistry_Destroy(W20Registry *, u32);
extern "C" void _ZdaPv(void *);

extern "C" void UiScene_DestroyObjects(W20Scene *p) {
    u32 i;
    if (p->f2c != 0) {
        p->f2c = 0;
        for (i = 0; i < *p->f24; i++) {
            UiObjectRegistry_Destroy(&gUiObjects, *p->f28[i].key);
            p->f28[i].obj = 0;
        }
        if (p->f10 != 0) {
            _ZdaPv(p->f10);
            p->f10 = 0;
        }
    }
}

#pragma thumb reset
