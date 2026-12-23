#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cd30;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206cd30 *e;
    u16 ref;
} UnkTab_0206cd30;
typedef struct {
    u32 a;
} UnkVal_0206cd30;
s32 ScriptVariant_ToInt(UnkVar_0206cd30 *key);
void ScriptVariant_dtor(UnkVar_0206cd30 *v);
void *_ZnwmPv(u32 size, void *p);
void ScriptVariant_ctorCopy(void *dst, UnkVar_0206cd30 *src);
#pragma thumb on
BOOL ScriptArrayType_RemoveElement(void *self, UnkVal_0206cd30 v, UnkVar_0206cd30 *key) {
    UnkTab_0206cd30 *t = (UnkTab_0206cd30 *)v.a;
    s32 i;
    s32 j;
    void *p;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    i = ScriptVariant_ToInt(key);
    if (i < 0 || i > t->n) {
        return FALSE;
    }
    if (i < t->n) {
        for (j = i; j < t->n - 1; j++) {
            ScriptVariant_dtor(&t->e[i]);
            p = _ZnwmPv(8, &t->e[i]);
            if (p != NULL) {
                ScriptVariant_ctorCopy(p, &t->e[i + 1]);
            }
        }
        ScriptVariant_dtor(&t->e[t->n] - 1);
        t->n--;
    }
    return TRUE;
}
#pragma thumb reset
