#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d524;
typedef struct {
    UnkVar_0206d524 key;
    UnkVar_0206d524 val;
} UnkPair_0206d524;
typedef struct {
    s32 n;
    u32 f4;
    u32 e;
} UnkMap_0206d524;
void ScriptVariant_Relocate(UnkVar_0206d524 *v);
#pragma thumb on
void ScriptMapType_Relocate(void *self, u32 *pv) {
    UnkMap_0206d524 *t = (UnkMap_0206d524 *)((u32)pv + *pv);
    u32 e;
    s32 i;
    *pv = (u32)t;
    e = t->e;
    if (e & 1) {
        t->e = (u32)&t->e + (e & ~1);
        for (i = 0; i < t->n; i++) {
            ScriptVariant_Relocate(&((UnkPair_0206d524 *)t->e)[i].key);
            ScriptVariant_Relocate(&((UnkPair_0206d524 *)t->e)[i].val);
        }
    }
}
#pragma thumb reset
