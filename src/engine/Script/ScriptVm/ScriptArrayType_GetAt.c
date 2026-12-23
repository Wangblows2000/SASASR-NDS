#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
} UnkEnt_0206cf10;

typedef struct {
    s32 n;
    s32 cap;
    UnkEnt_0206cf10 *e;
} UnkTab_0206cf10;

extern UnkEnt_0206cf10 kScriptNil;

UnkEnt_0206cf10 *ScriptArrayType_GetAt(void *a, UnkTab_0206cf10 **h, s32 i) {
    UnkTab_0206cf10 *t = *h;
    if (i >= 0 && i < t->n) {
        return &t->e[i];
    }
    return &kScriptNil;
}

#pragma thumb reset
