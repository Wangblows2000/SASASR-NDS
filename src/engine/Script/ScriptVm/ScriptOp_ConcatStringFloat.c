#include <nitro/types.h>
#include "w15/var.h"
s32 ScriptOp_PopFloat(void *vm);
void ScriptOp_PopString(UnkVar_w15 *out, void *vm);
u32 strlen(const char *s);
u32 ScriptVm_FormatFloat(char *out, s32 v);
void memcpy(void *d, const void *s, u32 n);
void *VMRefString_CreateWithLength(const char *s, u32 n);
void ScriptVm_PushRefString(void *vm, void *str);
#pragma thumb on
void ScriptOp_ConcatStringFloat(void *vm) {
    char buf[0x100];
    char tmp[0x40];
    UnkVar_w15 a;
    u32 la, n;
    s32 x = ScriptOp_PopFloat(vm);
    ScriptOp_PopString(&a, vm);
    la = strlen((const char *)a.a);
    n = ScriptVm_FormatFloat(tmp, x);
    memcpy(buf, (const char *)a.a, la);
    memcpy(buf + la, tmp, n + 1);
    ScriptVm_PushRefString(vm, VMRefString_CreateWithLength(buf, la + n + 1));
    ScriptVariant_dtor(&a);
}
#pragma thumb reset
