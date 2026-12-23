#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cfb8;
typedef struct {
    s32 n;
    s32 cap;
    UnkVar_0206cfb8 *e;
} UnkTab_0206cfb8;
void *ScriptHeap_Alloc(u32 size, u32 flags);
void ScriptHeap_Free(void *p);
void ScriptVariant_dtor(UnkVar_0206cfb8 *v);
void *_ZnwmPv(u32 size, void *p);
void ScriptVariant_ctorCopy(void *dst, UnkVar_0206cfb8 *src);
#pragma thumb on
void ScriptArray_Grow(UnkTab_0206cfb8 *t, s32 n) {
    s32 i;
    UnkVar_0206cfb8 *ne;
    void *p;
    UnkVar_0206cfb8 *q;
    if (n > t->cap) {
        ne = (UnkVar_0206cfb8 *)ScriptHeap_Alloc(n * 8, 0);
        for (i = 0; i < t->n; i++) {
            p = _ZnwmPv(8, &ne[i]);
            if (p != NULL) {
                ScriptVariant_ctorCopy(p, &t->e[i]);
            }
            ScriptVariant_dtor(&t->e[i]);
        }
        ScriptHeap_Free(t->e);
        t->cap = n;
        t->e = ne;
    }
    if (n > t->n) {
        for (i = t->n; i < n; i++) {
            q = (UnkVar_0206cfb8 *)_ZnwmPv(8, &t->e[i]);
            if (q != NULL) {
                q->a = 0;
                q->type = 0;
            }
        }
        t->n = n;
    }
}
#pragma thumb reset
