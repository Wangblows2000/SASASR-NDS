// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void UiObject_SetAnimOverrides(W20Obj *p, u8 a) {
    if (a == 0) {
        p->fcf = 0;
    } else {
        p->fcf |= a;
    }
    p->v50();
}

#pragma thumb reset
