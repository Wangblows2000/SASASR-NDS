// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" void UiScene_CalcObjectMemorySize(W20Scene *);
extern "C" void *_Znam(u32);
extern "C" void UiObjectRegistry_Create(W20Registry *, u32, u32, s32);

extern "C" void UiScene_CreateObjects(W20Scene *p, s32 a) {
    u32 i;
    if (p->f2c == 1) {
        return;
    }
    p->f2c = 1;
    UiScene_CalcObjectMemorySize(p);
    p->f10 = _Znam(p->f18);
    gUiObjects.f4 = p->f10;
    for (i = 0; i < *p->f24; i++) {
        UiObjectRegistry_Create(&gUiObjects, *p->f28[i].key, p->f30, a);
        p->f28[i].obj = UiObjectRegistry_Find(&gUiObjects, *p->f28[i].key);
    }
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].obj != 0) {
            p->f28[i].obj->v40();
            p->f28[i].obj->v45();
            p->f28[i].obj->v42(p);
        }
    }
}

#pragma thumb reset
