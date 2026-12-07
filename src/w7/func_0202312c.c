// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
extern "C" u8 *data_027e006c;
extern "C" void func_0200c7a4(void *, s32);
#pragma thumb on
extern "C" void func_0202312c(VCls *p) {
    func_0200c7a4(*(void **)(data_027e006c + 0x5c), 0);
    p->v80();
}
#pragma thumb reset
