// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/var.h"
typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u8 pad10[0x18];
    s32 f28;
} UnkCode_0206c2c8;
struct UnkVm_0206c2c8 {
    u32 f0;
    u32 f4;
    UnkCode_0206c2c8 *f8;
    u8 padc[0xa];
    u16 sp;
    u16 f18;
    u8 pad1a[0xa];
    s32 state;
};
typedef void (UnkVm_0206c2c8::*UnkPmf_0206c2c8)(s32, s32);
extern "C" UnkVar_w15 kScriptNil;
extern "C" UnkPmf_0206c2c8 data_0210bf7c;
extern "C" void ScriptVm_PushVariant(UnkVm_0206c2c8 *vm, UnkVar_w15 *v);
extern "C" void ScriptVm_PushInt(UnkVm_0206c2c8 *vm, s32 v);
#pragma thumb on
extern "C" void ScriptVm_CallMain(UnkVm_0206c2c8 *vm, s32 a, s32 b) {
    u16 sp;
    UnkPmf_0206c2c8 f;
    while ((sp = vm->sp) < vm->f8->f28) {
        ScriptVm_PushVariant(vm, &kScriptNil);
    }
    ScriptVm_PushInt(vm, 0);
    ScriptVm_PushInt(vm, 0);
    ScriptVm_PushInt(vm, vm->state);
    if (vm->state != 0) {
        ScriptVm_PushInt(vm, vm->f4 - ((u32)vm->f8 + vm->f8->fc));
        ScriptVm_PushInt(vm, vm->f18);
    }
    vm->state = 4;
    vm->f18 = sp;
    f = data_0210bf7c;
    (vm->*f)(a, b);
}
#pragma thumb reset
