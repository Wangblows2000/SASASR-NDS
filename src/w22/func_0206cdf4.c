#include <nitro/types.h>
typedef struct {
    u32 a;
    s32 type;
} UnkVar_0206cdf4;
typedef struct {
    s32 n;
    s32 cap;
    UnkVar_0206cdf4 *e;
    u16 ref;
} UnkTab_0206cdf4;
typedef struct {
    u32 f0;
    u32 f4;
    u8 *types;
    u32 *vals;
    s32 n;
    UnkVar_0206cdf4 out;
} UnkSrc_0206cdf4;
typedef struct {
    u32 f0;
    s32 type;
} UnkSelf_0206cdf4;
void *func_02053b88(u32 size, u32 flags);
void *func_02038334(u32 size, void *p);
void func_0206c1e8(u32 a, u8 type);
void func_0206c61c(UnkVar_0206cdf4 *dst, UnkVar_0206cdf4 *src);
void func_0206c784(UnkVar_0206cdf4 *v);
#pragma thumb on
BOOL func_0206cdf4(UnkSelf_0206cdf4 *self, UnkSrc_0206cdf4 *src) {
    UnkTab_0206cdf4 *t;
    s32 i = 0;
    UnkVar_0206cdf4 *p;
    UnkVar_0206cdf4 tmp;
    t = (UnkTab_0206cdf4 *)func_02053b88(0x10, 0);
    t->n = src->n;
    t->cap = src->n;
    t->ref = 0;
    if (t->n == 0) {
        t->e = NULL;
    } else {
        t->e = (UnkVar_0206cdf4 *)func_02053b88(t->n * 8, 0);
        if (src->vals == NULL || src->types == NULL) {
            for (i = 0; i < src->n; i++) {
                p = (UnkVar_0206cdf4 *)func_02038334(8, &t->e[i]);
                if (p != NULL) {
                    p->a = 0;
                    p->type = 0;
                }
            }
        } else {
            for (i = 0; i < src->n; i++) {
                p = (UnkVar_0206cdf4 *)func_02038334(8, &t->e[i]);
                if (p != NULL) {
                    u8 ty = src->types[i];
                    p->a = src->vals[i];
                    p->type = ty;
                    func_0206c1e8(p->a, ty);
                }
            }
        }
    }
    tmp.a = (u32)t;
    tmp.type = self->type;
    func_0206c1e8(tmp.a, tmp.type);
    func_0206c61c(&src->out, &tmp);
    func_0206c784(&tmp);
    return TRUE;
}
#pragma thumb reset
