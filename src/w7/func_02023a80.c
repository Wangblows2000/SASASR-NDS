// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
extern "C" u8 *data_027e006c;
extern "C" void func_02031f28(void *);
#pragma thumb on
extern "C" void func_02023a80(VCls *p) {
    func_02031f28(data_027e006c);
    p->v84();
    p->v80();
}
#pragma thumb reset
