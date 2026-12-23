// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
extern "C" void UiObject_Enable(W20Obj *p) {
    p->b5 = 0;
    p->v16();
    p->v20();
}

#pragma thumb reset
