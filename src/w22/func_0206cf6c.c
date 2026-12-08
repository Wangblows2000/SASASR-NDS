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
void func_0206c784(UnkVar_0206cf6c *v);
void *func_02038334(u32 size, void *p);
void func_0206c770(void *dst, UnkVar_0206cf6c *src);
#pragma thumb on
void func_0206cf6c(void *self, UnkTab_0206cf6c **pv, s32 i) {
    UnkTab_0206cf6c *t = *pv;
    void *p;
    if (i >= 0 && i < t->n) {
        for (; i < t->n - 1; i++) {
            func_0206c784(&t->e[i]);
            p = func_02038334(8, &t->e[i]);
            if (p != NULL) {
                func_0206c770(p, &t->e[i + 1]);
            }
        }
        t->n--;
    }
}
#pragma thumb reset
