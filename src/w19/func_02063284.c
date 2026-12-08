// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/base.h>

extern "C" {
extern u8 data_0210aa24[];
void func_02038344(void *p);
}

#pragma thumb on
extern "C" W19BaseRaw *func_02063284(W19BaseRaw *o) {
    o->vtbl = data_0210aa24;
    ((W19Base *)o)->Detach();
    ((W19Base *)o)->Release();
    func_02038344(o);
    return o;
}
#pragma thumb reset
