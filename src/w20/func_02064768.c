// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" void func_02063e34(W20Registry *, u32);
extern "C" void func_02038350(void *);

extern "C" void func_02064768(W20Scene *p) {
    u32 i;
    if (p->f2c != 0) {
        p->f2c = 0;
        for (i = 0; i < *p->f24; i++) {
            func_02063e34(&data_02118bec, *p->f28[i].key);
            p->f28[i].obj = 0;
        }
        if (p->f10 != 0) {
            func_02038350(p->f10);
            p->f10 = 0;
        }
    }
}

#pragma thumb reset
