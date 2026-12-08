// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u8 pad0[0x20];
    s32 f20;
} UnkCode_0206c460;
struct UnkVm_0206c460 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    UnkCode_0206c460 *f8;
    u32 *fc;
    u8 *f10;
    u16 cap;
    u16 sp;
};
extern "C" u8 data_0210bf8c[];
extern "C" u8 data_0210bf94[];
extern "C" void func_020e1294(void *dst, const void *src, u32 n);
#pragma thumb on
extern "C" void func_0206c460(UnkVm_0206c460 *vm) {
    void *p;
    if (vm->sp + 1 < vm->cap) {
        return;
    }
    if (vm->f8 != NULL) {
        vm->cap += vm->f8->f20;
    } else {
        vm->cap += 0x20;
    }
    p = vm->Alloc(vm->cap * 4, data_0210bf8c);
    if (vm->fc != NULL) {
        func_020e1294(p, vm->fc, vm->sp * 4);
        vm->Free(vm->fc);
    }
    vm->fc = (u32 *)p;
    p = vm->Alloc(vm->cap, data_0210bf94);
    if (vm->f10 != NULL) {
        func_020e1294(p, vm->f10, vm->sp);
        vm->Free(vm->f10);
    }
    vm->f10 = (u8 *)p;
}
#pragma thumb reset
