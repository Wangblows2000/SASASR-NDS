#include <nitro/types.h>
typedef struct {
    u32 a;
} UnkVal_0206d1ac;
void ScriptVariant_SetInt(void *out, s32 x);
void ScriptVariant_SetFloat(void *out, float x);
#pragma thumb on
BOOL ScriptMapType_Convert(void *self, UnkVal_0206d1ac v, s32 type, void *out) {
    s32 *p = (s32 *)v.a;
    switch (type) {
    case 2:
        ScriptVariant_SetInt(out, *p);
        return TRUE;
    case 1:
        ScriptVariant_SetFloat(out, (float)*p);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
