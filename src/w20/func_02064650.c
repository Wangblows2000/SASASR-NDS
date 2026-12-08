// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" void func_020647b4(W20Scene *);
extern "C" void *func_02038338(u32);
extern "C" void func_02063c8c(W20Registry *, u32, u32, s32);

extern "C" void func_02064650(W20Scene *p, s32 a) {
    u32 i;
    if (p->f2c == 1) {
        return;
    }
    p->f2c = 1;
    func_020647b4(p);
    p->f10 = func_02038338(p->f18);
    data_02118bec.f4 = p->f10;
    for (i = 0; i < *p->f24; i++) {
        func_02063c8c(&data_02118bec, *p->f28[i].key, p->f30, a);
        p->f28[i].obj = func_02063c1c(&data_02118bec, *p->f28[i].key);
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
