// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/base.h>

extern "C" {
extern u8 UiObject_vtable[];
void _ZdlPv(void *p);
}

#pragma thumb on
extern "C" W19BaseRaw *UiObject_deletingDtor(W19BaseRaw *o) {
    o->vtbl = UiObject_vtable;
    ((W19Base *)o)->Detach();
    ((W19Base *)o)->Release();
    _ZdlPv(o);
    return o;
}
#pragma thumb reset
