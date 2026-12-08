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
s32 func_0206a0a0(UnkVar_0206cd30 *key);
void func_0206c784(UnkVar_0206cd30 *v);
void *func_02038334(u32 size, void *p);
void func_0206c770(void *dst, UnkVar_0206cd30 *src);
#pragma thumb on
BOOL func_0206cd30(void *self, UnkVal_0206cd30 v, UnkVar_0206cd30 *key) {
    UnkTab_0206cd30 *t = (UnkTab_0206cd30 *)v.a;
    s32 i;
    s32 j;
    void *p;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    i = func_0206a0a0(key);
    if (i < 0 || i > t->n) {
        return FALSE;
    }
    if (i < t->n) {
        for (j = i; j < t->n - 1; j++) {
            func_0206c784(&t->e[i]);
            p = func_02038334(8, &t->e[i]);
            if (p != NULL) {
                func_0206c770(p, &t->e[i + 1]);
            }
        }
        func_0206c784(&t->e[t->n] - 1);
        t->n--;
    }
    return TRUE;
}
#pragma thumb reset
