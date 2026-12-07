// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
struct UnkClass_020239f0 : VCls {
    u32 f4;
    u8 *f8;
};
extern "C" u8 *data_027e006c;
extern "C" void func_02030c44(void *, s32);
extern "C" void func_02007898(void *);
#pragma thumb on
extern "C" void func_020239f0(UnkClass_020239f0 *p) {
    if (p->f8[0xacc] != 0) {
        p->v7c();
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    p->v78();
}
#pragma thumb reset
