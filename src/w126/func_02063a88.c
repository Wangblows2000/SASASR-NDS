// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void func_02063a88(W20Obj *p, s32 a) {
    if (a != 0) {
        if (p->fd8 != 0) {
            if (p->fd8->b0) {
                p->b0 = 1;
            }
        } else {
            p->b0 = 1;
        }
    } else {
        p->b0 = 1;
    }
    if (p->b0 == 1) {
        p->v16();
    }
}

#pragma thumb reset
