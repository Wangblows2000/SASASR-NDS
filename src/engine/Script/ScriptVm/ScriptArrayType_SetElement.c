#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206ccec;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206ccec *e;
    u16 ref;
} UnkTab_0206ccec;
typedef struct {
    u32 a;
} UnkVal_0206ccec;
s32 ScriptVariant_ToInt(UnkVar_0206ccec *key);
void ScriptArray_Grow(UnkTab_0206ccec *t, s32 n);
void ScriptVariant_Assign(UnkVar_0206ccec *dst, UnkVar_0206ccec *src);
#pragma thumb on
BOOL ScriptArrayType_SetElement(void *self, UnkVal_0206ccec v, UnkVar_0206ccec *key, UnkVar_0206ccec *src) {
    UnkTab_0206ccec *t = (UnkTab_0206ccec *)v.a;
    s32 i;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    i = ScriptVariant_ToInt(key);
    ScriptArray_Grow(t, i + 1);
    ScriptVariant_Assign(&t->e[i], src);
    return TRUE;
}
#pragma thumb reset
