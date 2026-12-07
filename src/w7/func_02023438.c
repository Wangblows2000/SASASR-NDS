// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
struct UnkClass_02023438 : VCls {
    u32 f4;
    u8 *f8;
    u8 fc[0x218 - 0xc];
    s32 f218;
};
extern "C" u8 *data_027e006c;
extern "C" void func_020213dc(void *);
extern "C" void func_020215d0(void *, s32);
extern "C" void func_02021150(void *);
extern "C" void func_0202156c(void *);
extern "C" void func_02030c44(void *, s32);
extern "C" void func_02007898(void *);
extern "C" s32 func_02031f90(void *);
extern "C" void func_0200c688(void *, void *, s32);
extern "C" void func_0200c778(void *);
extern "C" void func_02021550(void *);
extern "C" void func_020214b0(void *);
#pragma thumb on
extern "C" void func_02023438(UnkClass_02023438 *p) {
    if (p->f218 == 0) {
        func_020213dc(p);
    }
    func_020215d0(p, 1);
    if (p->f8[0xacc] == 0) {
        func_02021150(p->fc);
    }
    if (p->f8[0xacc] != 0) {
        p->v7c();
        func_0202156c(p);
        func_02030c44(data_027e006c, 3);
        func_02007898(*(void **)(data_027e006c + 0x4c));
    }
    p->v78();
    if (p->f8[0xacc] != 0) {
        if (func_02031f90(data_027e006c)) {
            func_0200c688(*(void **)(data_027e006c + 0x5c), p->f8, 1);
            func_0200c778(*(void **)(data_027e006c + 0x5c));
        } else {
            func_0200c688(*(void **)(data_027e006c + 0x5c), p->f8, 0);
            func_02021550(p);
            func_020214b0(p);
        }
    }
    p->v6c();
}
#pragma thumb reset
