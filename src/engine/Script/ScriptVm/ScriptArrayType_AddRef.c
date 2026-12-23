#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    u16 ref;
} UnkObj_0206cac0;

typedef struct {
    UnkObj_0206cac0 *p;
} UnkHandle_0206cac0;

void ScriptArrayType_AddRef(void *a, UnkHandle_0206cac0 h) {
    if (h.p->ref != 0xffff) {
        h.p->ref++;
    }
}

#pragma thumb reset
