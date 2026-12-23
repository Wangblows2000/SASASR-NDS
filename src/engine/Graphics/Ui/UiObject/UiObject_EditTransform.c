// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" u8 *UiObject_EditTransform(W20Obj *p) {
    p->b4 = 1;
    p->v16();
    return p->f30;
}

#pragma thumb reset
