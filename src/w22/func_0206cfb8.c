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
void *func_02053b88(u32 size, u32 flags);
void func_02053c04(void *p);
void func_0206c784(UnkVar_0206cfb8 *v);
void *func_02038334(u32 size, void *p);
void func_0206c770(void *dst, UnkVar_0206cfb8 *src);
#pragma thumb on
void func_0206cfb8(UnkTab_0206cfb8 *t, s32 n) {
    s32 i;
    UnkVar_0206cfb8 *ne;
    void *p;
    UnkVar_0206cfb8 *q;
    if (n > t->cap) {
        ne = (UnkVar_0206cfb8 *)func_02053b88(n * 8, 0);
        for (i = 0; i < t->n; i++) {
            p = func_02038334(8, &ne[i]);
            if (p != NULL) {
                func_0206c770(p, &t->e[i]);
            }
            func_0206c784(&t->e[i]);
        }
        func_02053c04(t->e);
        t->cap = n;
        t->e = ne;
    }
    if (n > t->n) {
        for (i = t->n; i < n; i++) {
            q = (UnkVar_0206cfb8 *)func_02038334(8, &t->e[i]);
            if (q != NULL) {
                q->a = 0;
                q->type = 0;
            }
        }
        t->n = n;
    }
}
#pragma thumb reset
