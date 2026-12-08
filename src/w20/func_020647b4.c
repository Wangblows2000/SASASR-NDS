// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

extern "C" u32 func_02063fe8(W20Registry *, u32, u32);

extern "C" void func_020647b4(W20Scene *p) {
    u32 sum = 0;
    u32 i;
    for (i = 0; i < *p->f24; i++) {
        if (p->f28[i].key != 0) {
            sum += func_02063fe8(&data_02118bec, *p->f28[i].key, p->f30);
        }
    }
    p->f18 = sum;
}

#pragma thumb reset
