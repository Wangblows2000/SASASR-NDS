#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

#pragma thumb on

void ScriptValue_ctorPointer(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

s32 ScriptValue_ctorText(u8 *p0, s32 p1) {
    s32 t0 = ((s32 (*)())VMRefString_Create)(p1);
    *(u32 *)p0 = (t0 + 0x2);
    return (s32)p0;
}

#pragma thumb reset

