#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

typedef struct UnkVm_0206c460 UnkVm_0206c460;

#pragma thumb on
void ScriptVm_PushVariant(UnkVm_0206c5a0 *vm, const ScriptVariant *v) {
    ScriptVm_GrowStack((UnkVm_0206c460 *)vm);
    ScriptValue_AddRef(*(UnkVal_func_0206c1e8 *)&v->value, v->type);
    vm->fc[vm->sp] = *(UnkW_0206c5a0 *)v;
    vm->f10[vm->sp] = v->type;
    vm->sp++;
}
#pragma thumb reset
