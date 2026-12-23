// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void UiObject_Update(W20Obj *p) {
    if (p->b3 && p->fe8[0x2d] == 0) {
        p->v47();
    }
    if (!p->b3 && p->f3b == 0) {
        p->v17();
    }
    if (p->fcc != 0 && !p->b1) {
        p->v16();
    }
    if (p->b2 == 1 && !p->b3) {
        p->v21();
    }
    if (!p->b4 && p->fe0 != NULL) {
        p->b4 = p->fe0->b4;
    }
}

#pragma thumb reset
