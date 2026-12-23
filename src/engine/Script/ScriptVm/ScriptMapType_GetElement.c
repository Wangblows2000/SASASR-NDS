#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d398;
typedef struct {
    UnkVar_0206d398 key;
    UnkVar_0206d398 val;
} UnkPair_0206d398;
typedef struct {
    u8 pad0[0x18];
    UnkVar_0206d398 val;
} UnkNode_0206d398;
typedef struct {
    s32 n;
    u32 root;
    UnkPair_0206d398 *e;
    u16 ref;
} UnkMap_0206d398;
typedef struct {
    u32 a;
} UnkVal_0206d398;
UnkNode_0206d398 *ScriptMapTree_Find(u32 *root, UnkVar_0206d398 *key);
BOOL ScriptVariant_Less(UnkVar_0206d398 *a, UnkVar_0206d398 *b);
void ScriptVariant_Assign(UnkVar_0206d398 *dst, UnkVar_0206d398 *src);
#pragma thumb on
BOOL ScriptMapType_GetElement(void *self, UnkVal_0206d398 v, UnkVar_0206d398 *key, UnkVar_0206d398 *out) {
    UnkMap_0206d398 *t = (UnkMap_0206d398 *)v.a;
    UnkNode_0206d398 *n;
    s32 hi;
    s32 lo;
    s32 mid;
    if (t->ref != 0xffff) {
        n = ScriptMapTree_Find(&t->root, key);
        if (n == NULL) {
            return FALSE;
        }
        ScriptVariant_Assign(out, &n->val);
        return TRUE;
    }
    if (t->n > 0) {
        lo = 0;
        hi = t->n - 1;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;
            if (ScriptVariant_Less(&t->e[mid].key, key)) {
                lo = mid + 1;
            } else if (ScriptVariant_Less(key, &t->e[mid].key)) {
                hi = mid - 1;
            } else {
                ScriptVariant_Assign(out, &t->e[mid].val);
                return TRUE;
            }
        }
    }
    return FALSE;
}
#pragma thumb reset
