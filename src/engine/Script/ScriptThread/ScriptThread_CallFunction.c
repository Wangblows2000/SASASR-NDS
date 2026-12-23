#include <nitro/types.h>

#pragma thumb on

void ScriptVm_CallFunction(void *o, s32 a, s32 b, s32 c);

void ScriptThread_CallFunction(u8 *o, s32 a, s32 b, s32 c, s32 e) {
    *(s32 *)(o + 0x28) = e;
    ScriptVm_CallFunction(o, a, b, c);
}

#pragma thumb reset
