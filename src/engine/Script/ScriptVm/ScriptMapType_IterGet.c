#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d32c;
typedef struct {
    UnkVar_0206d32c key;
    UnkVar_0206d32c val;
} UnkPair_0206d32c;
typedef struct {
    u8 pad0[0x10];
    UnkVar_0206d32c key;
    UnkVar_0206d32c val;
} UnkNode_0206d32c;
typedef struct {
    s32 n;
    u32 root;
    UnkPair_0206d32c *e;
    u16 ref;
} UnkMap_0206d32c;
typedef struct {
    u32 a;
} UnkVal_0206d32c;
void ScriptVariant_Assign(UnkVar_0206d32c *dst, UnkVar_0206d32c *src);
#pragma thumb on
BOOL ScriptMapType_IterGet(void *self, UnkVal_0206d32c v, s32 it, UnkVar_0206d32c *key, UnkVar_0206d32c *val) {
    UnkMap_0206d32c *t = (UnkMap_0206d32c *)v.a;
    if (t->ref == 0xffff) {
        if (it >= 0 && it < t->n) {
            ScriptVariant_Assign(key, &t->e[it].key);
            ScriptVariant_Assign(val, &t->e[it].val);
            return TRUE;
        }
    } else if (it != 0) {
        ScriptVariant_Assign(key, &((UnkNode_0206d32c *)it)->key);
        ScriptVariant_Assign(val, &((UnkNode_0206d32c *)it)->val);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
