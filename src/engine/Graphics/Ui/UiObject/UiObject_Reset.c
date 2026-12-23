// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void UiObject_Reset(W20Obj *p) {
    p->fc8 = 0;
    p->b3 = 0;
    p->f68 = 0;
    p->v50();
    p->fcf = 0;
    p->b4 = 1;
    p->v16();
    p->v21();
    p->v46(p->ff8);
}

#pragma thumb reset
