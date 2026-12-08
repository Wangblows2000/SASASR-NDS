// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u8 pad0[0xc];
    u32 fc;
} UnkCode_0206c358;
struct UnkVm_0206c358 {
    u32 f0;
    u32 f4;
    UnkCode_0206c358 *f8;
    u8 padc[0xa];
    u16 sp;
    u16 f18;
    u8 pad1a[0xa];
    s32 state;
};
typedef s32 (UnkVm_0206c358::*UnkPmf_0206c358)(s32, s32);
extern "C" UnkPmf_0206c358 data_0210bf84;
extern "C" void func_0206c500(UnkVm_0206c358 *vm, s32 v);
extern "C" void func_0206b2f4(u32 *p, u32 v);
#pragma thumb on
extern "C" s32 func_0206c358(UnkVm_0206c358 *vm, s32 a, s32 b, s32 off) {
    u16 sp;
    UnkPmf_0206c358 f;
    u32 c;
    if (off == -1) {
        return 1;
    }
    sp = vm->sp;
    func_0206c500(vm, 0);
    func_0206c500(vm, 0);
    func_0206c500(vm, vm->state);
    if (vm->state != 0) {
        func_0206c500(vm, vm->f4 - ((u32)vm->f8 + vm->f8->fc));
        func_0206c500(vm, vm->f18);
    }
    vm->state = 4;
    c = (u32)vm->f8 + off;
    vm->f18 = sp;
    func_0206b2f4(&vm->f4, c + vm->f8->fc);
    f = data_0210bf84;
    return (vm->*f)(a, b);
}
#pragma thumb reset
