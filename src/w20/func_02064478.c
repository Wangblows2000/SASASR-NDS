// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
struct UnkRes_02064478 {
    u32 f0;
    s32 f4;
};
extern "C" UnkRes_02064478 *func_02062834(void *, s32);
extern "C" UnkRes_02064478 *func_020627ec(void *, s32);

extern "C" BOOL func_02064478(W20Obj *p, s32 a, s32 b) {
    UnkRes_02064478 *x = func_02062834(p->fd4, p->f68);
    UnkRes_02064478 *y = func_02062834(p->fd4, p->f68);
    UnkRes_02064478 *z = func_020627ec(p->fd4, a);
    if (x == 0 || y == 0 || z == 0) {
        p->v34();
        return FALSE;
    }
    p->fc2 = 1;
    p->v04(x->f4, y->f4, z->f4, b, 1, 1);
    return TRUE;
}

#pragma thumb reset
