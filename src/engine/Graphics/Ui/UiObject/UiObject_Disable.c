// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void UiObject_Disable(W20Obj *p) {
    p->v17();
    p->v21();
    p->b5 = 1;
}

#pragma thumb reset
