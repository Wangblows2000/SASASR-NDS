// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
static inline BOOL f(W20Obj *q) { if (q != 0 && !q->b0) return TRUE; return FALSE; }
extern "C" void func_02063a88(W20Obj *p, s32 a) {
    if (!a || !f(p->fd8)) p->b0 = 1;
    if (p->b0 == 1) {
        p->v16();
    }
}

#pragma thumb reset
