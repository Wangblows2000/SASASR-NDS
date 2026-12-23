#include <nitro/types.h>
#include "w15/var.h"
typedef struct {
    u8 pad0[0x24];
    s32 state;
} UnkVm_0206c278;
extern UnkVar_w15 kScriptNil;
s32 ScriptVm_Execute(UnkVm_0206c278 *vm, void *out, s32 a);
#pragma thumb on
s32 ScriptVm_ContinueExecution(UnkVm_0206c278 *vm, void *out, s32 a) {
    switch (vm->state) {
    case 0:
    case 3:
        ScriptVariant_Assign(out, &kScriptNil);
        return 0;
    case 4:
    default:
        return ScriptVm_Execute(vm, out, a);
    }
}
#pragma thumb reset
