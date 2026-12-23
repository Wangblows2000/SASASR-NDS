#include <nitro/types.h>

typedef struct { u32 *p; } UnkHandle_0206d248;

#pragma thumb on
BOOL ScriptMapType_GetCount(void *a, UnkHandle_0206d248 h, u32 *out) {
    *out = *h.p;
    return TRUE;
}
#pragma thumb reset
