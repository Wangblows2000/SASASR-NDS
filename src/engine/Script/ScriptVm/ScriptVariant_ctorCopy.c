#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
    u32 type;
} UnkVar_0206c770;

void ScriptVariant_AddRef(UnkVar_0206c770 *v);

UnkVar_0206c770 *ScriptVariant_ctorCopy(UnkVar_0206c770 *d, const UnkVar_0206c770 *s) {
    d->type = s->type;
    d->v = s->v;
    ScriptVariant_AddRef(d);
    return d;
}

#pragma thumb reset
