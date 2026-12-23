// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern u32 gUiCurrentPackage;
extern "C" void UiSceneMapNode_ctor(W20Scene *);
extern "C" void *_Znam(u32);

extern "C" W20Scene *UiScene_ctor(W20Scene *p, W20SceneRes *res) {
    u32 *keys;
    u32 i;
    UiSceneMapNode_ctor(p);
    p->f2c = 0;
    p->f2d = 0;
    p->f20 = 0;
    p->f24 = 0;
    p->f28 = 0;
    p->f30 = 0;
    p->f10 = 0;
    p->f18 = 0;
    p->f30 = gUiCurrentPackage;
    p->f1c = res;
    p->f20 = res->f0;
    p->f24 = &res->count;
    if (res->count != 0) {
        p->f28 = (W20SceneEntry *)_Znam(res->count * 8);
    }
    keys = p->f1c->keys;
    for (i = 0; i < *p->f24; i++) {
        p->f28[i].key = &keys[i];
        p->f28[i].obj = 0;
    }
    return p;
}

#pragma thumb reset
