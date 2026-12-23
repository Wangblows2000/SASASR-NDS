#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206cdbc;
typedef struct {
    s32 n;
    u32 f4;
    u32 e;
} UnkTab_0206cdbc;
void ScriptVariant_Relocate(UnkVar_0206cdbc *v);
#pragma thumb on
void ScriptArrayType_Relocate(void *self, u32 *pv) {
    UnkTab_0206cdbc *t = (UnkTab_0206cdbc *)((u32)pv + *pv);
    u32 e;
    s32 i;
    *pv = (u32)t;
    e = t->e;
    if (e & 1) {
        t->e = (u32)&t->e + (e & ~1);
        for (i = 0; i < t->n; i++) {
            ScriptVariant_Relocate(&((UnkVar_0206cdbc *)t->e)[i]);
        }
    }
}
#pragma thumb reset
