#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
    u32 type;
} UnkVar_0206c770;

void func_0206c198(UnkVar_0206c770 *v);

UnkVar_0206c770 *func_0206c770(UnkVar_0206c770 *d, const UnkVar_0206c770 *s) {
    d->type = s->type;
    d->v = s->v;
    func_0206c198(d);
    return d;
}

#pragma thumb reset
