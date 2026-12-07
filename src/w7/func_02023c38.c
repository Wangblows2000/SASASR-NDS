// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
extern "C" u8 *data_027e006c;
extern "C" s32 func_02031f28(void *);
extern "C" s32 func_02032024(void *);
extern "C" void func_0200dcf4(void *, s32);
#pragma thumb on
extern "C" void func_02023c38(VCls *p) {
    s32 f = func_02031f28(data_027e006c) != 0;
    if (func_02032024(data_027e006c) == 0) f = 1;
    if (!f) p->v20();
    func_0200dcf4(*(void **)(data_027e006c + 0x58), f);
    p->v84();
}
#pragma thumb reset
