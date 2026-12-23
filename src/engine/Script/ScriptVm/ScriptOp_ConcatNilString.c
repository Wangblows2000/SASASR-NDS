#include <nitro/types.h>
#include "w15/var.h"
void ScriptOp_PopString(UnkVar_w15 *out, void *vm);
u32 strlen(const char *s);
void memcpy(void *d, const void *s, u32 n);
void *VMRefString_CreateWithLength(const char *s, u32 n);
void ScriptVm_PushRefString(void *vm, void *str);
#pragma thumb on
void ScriptOp_ConcatNilString(void *vm) {
    char buf[0x80];
    UnkVar_w15 a;
    UnkVar_w15 b;
    const char *sb;
    u32 lb, la;
    ScriptOp_PopString(&a, vm);
    ScriptOp_PopString(&b, vm);
    sb = (const char *)b.a;
    lb = strlen(sb);
    la = strlen((const char *)a.a);
    memcpy(buf, sb, lb);
    memcpy(buf + lb, (const char *)a.a, la + 1);
    ScriptVm_PushRefString(vm, VMRefString_CreateWithLength(buf, lb + la + 1));
    ScriptVariant_dtor(&b);
    ScriptVariant_dtor(&a);
}
#pragma thumb reset
