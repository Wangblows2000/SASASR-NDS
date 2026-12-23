// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVm_0206c85c {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    void *f8;
    u32 *fc;
    u8 *f10;
    u16 cap;
    u16 sp;
    u16 f18;
    u8 pad1a[0xa];
    s32 state;
};
extern "C" void ScriptVm_PopN(UnkVm_0206c85c *vm, u32 n);
#pragma thumb on
extern "C" void ScriptVm_ClearStack(UnkVm_0206c85c *vm) {
    ScriptVm_PopN(vm, vm->sp);
    if (vm->fc != NULL) {
        vm->Free(vm->fc);
        vm->fc = 0;
    }
    if (vm->f10 != NULL) {
        vm->Free(vm->f10);
        vm->f10 = 0;
    }
    vm->f18 = 0;
    vm->state = 0;
    vm->cap = 0;
}
#pragma thumb reset
