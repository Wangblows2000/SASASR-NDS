#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u16 ref;
} UnkObj_0206d060;

typedef struct {
    UnkObj_0206d060 *p;
} UnkHandle_0206d060;

void ScriptMapType_AddRef(void *a, UnkHandle_0206d060 h) {
    if (h.p->ref != 0xffff) {
        h.p->ref = *(volatile u16 *)&h.p->ref + 1;
    }
}

#pragma thumb reset
