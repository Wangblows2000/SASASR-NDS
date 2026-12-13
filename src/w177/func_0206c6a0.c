#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
    u32 type;
} UnkVar_0206c6a0;

void func_0206c1c0(UnkVar_0206c6a0 *v);
void func_0206c5e8(u32 *out, void *p);

void func_0206c6a0(UnkVar_0206c6a0 *v, void *p) {
    u32 h;
    func_0206c1c0(v);
    v->type = 6;
    func_0206c5e8(&h, p);
    v->v = h;
}

#pragma thumb reset
