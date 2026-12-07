// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
struct UnkClass_020240c4 : VCls {
    u32 f4;
    void *f8;
    u32 fc;
    u32 f10;
};
extern "C" u8 *data_027e006c;
extern "C" void func_02024024(void);
extern "C" s32 func_02031f28(void *);
extern "C" s32 func_02032024(void *);
extern "C" void func_02031f9c(void *, void *);
extern "C" void func_0200dcf4(void *, s32);
#pragma thumb on
extern "C" void func_020240c4(UnkClass_020240c4 *p) {
    s32 r;
    u8 *g;
    func_02024024();
    r = func_02031f28(data_027e006c);
    p->v84();
    p->v78();
    g = data_027e006c;
    if (r == 0 || *(volatile u32 *)0x02fffc3c > p->f10 + 180) {
        func_02031f9c(g, p->f8);
    }
    func_0200dcf4(*(void **)(data_027e006c + 0x58), (r > 0 || func_02032024(data_027e006c) == 0) ? 1 : 0);
}
#pragma thumb reset
