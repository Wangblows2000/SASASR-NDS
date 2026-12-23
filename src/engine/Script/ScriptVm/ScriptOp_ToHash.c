#include <nitro/types.h>
#include "w15/var.h"
void ScriptOp_PopString(UnkVar_w15 *out, void *vm);
u32 strlen(const char *s);
s32 Hash_Lookup2(const char *s, u32 len, u32 poly);
void ScriptVm_PushUint(void *vm, s32 v);
#pragma thumb on
void ScriptOp_ToHash(void *vm) {
    UnkVar_w15 t;
    const char *s;
    ScriptOp_PopString(&t, vm);
    s = (const char *)t.a;
    ScriptVm_PushUint(vm, Hash_Lookup2(s, strlen(s), 0x04c11db7));
    ScriptVariant_dtor(&t);
}
#pragma thumb reset
