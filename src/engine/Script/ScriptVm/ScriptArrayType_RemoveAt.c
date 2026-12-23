#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cf6c;
typedef struct {
    s32 n;
    u32 f4;
    UnkVar_0206cf6c *e;
} UnkTab_0206cf6c;
void ScriptVariant_dtor(UnkVar_0206cf6c *v);
void *_ZnwmPv(u32 size, void *p);
void ScriptVariant_ctorCopy(void *dst, UnkVar_0206cf6c *src);
#pragma thumb on
void ScriptArrayType_RemoveAt(void *self, UnkTab_0206cf6c **pv, s32 i) {
    UnkTab_0206cf6c *t = *pv;
    void *p;
    if (i >= 0 && i < t->n) {
        for (; i < t->n - 1; i++) {
            ScriptVariant_dtor(&t->e[i]);
            p = _ZnwmPv(8, &t->e[i]);
            if (p != NULL) {
                ScriptVariant_ctorCopy(p, &t->e[i + 1]);
            }
        }
        t->n--;
    }
}
#pragma thumb reset
