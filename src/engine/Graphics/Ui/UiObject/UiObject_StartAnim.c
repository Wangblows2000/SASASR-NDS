// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on

extern "C" void UiObject_StartAnim(W20Obj *p, s32 a, s32 b, s32 c, u8 d, s32 e) {
    p->b3 = 1;
    if (a == b && a == c && e != -1) {
        p->b3 = 0;
        if (p->f5c != a) {
            p->b4 = 1;
        }
    }
    p->f58 = d;
    p->fc2 = e;
    p->f5c = a;
    p->f68 = a;
    p->fc8 = 0;
    p->b4 = 1;
    p->f64 = b;
    p->f60 = c;
    p->v50();
    p->v16();
    p->v20();
}

#pragma thumb reset
