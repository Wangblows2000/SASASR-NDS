#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 *p;
} UnkHandle_0206cc18;

BOOL ScriptArrayType_GetCount(void *a, UnkHandle_0206cc18 h, u32 *out) {
    *out = *h.p;
    return TRUE;
}

#pragma thumb reset
