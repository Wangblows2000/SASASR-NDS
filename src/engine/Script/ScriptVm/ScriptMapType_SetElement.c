#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d448;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    UnkVar_0206d448 key;
    UnkVar_0206d448 val;
} UnkNode_0206d448;
typedef struct {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
} UnkMap_0206d448;
typedef struct {
    u32 a;
} UnkVal_0206d448;
UnkNode_0206d448 *ScriptMapTree_Find(u32 *root, UnkVar_0206d448 *key);
void ScriptMapTree_Insert(u32 *root, UnkNode_0206d448 *n);
void *ScriptHeap_Alloc(u32 size, u32 flags);
void *_ZnwmPv(u32 size, void *p);
void ScriptVariant_Assign(UnkVar_0206d448 *dst, UnkVar_0206d448 *src);
#pragma thumb on
BOOL ScriptMapType_SetElement(void *self, UnkVal_0206d448 v, UnkVar_0206d448 *key, UnkVar_0206d448 *val) {
    UnkMap_0206d448 *t = (UnkMap_0206d448 *)v.a;
    UnkNode_0206d448 *n;
    UnkNode_0206d448 *p;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    n = ScriptMapTree_Find(&t->root, key);
    if (n == NULL) {
        n = (UnkNode_0206d448 *)ScriptHeap_Alloc(0x20, 0);
        p = (UnkNode_0206d448 *)_ZnwmPv(0x20, n);
        if (p != NULL) {
            p->f0 = 0;
            p->f4 = 0;
            p->f8 = 0;
            p->fc = 0;
            p->key.a = 0;
            p->key.type = 0;
            p->val.a = 0;
            p->val.type = 0;
        }
        ScriptVariant_Assign(&n->key, key);
        ScriptVariant_Assign(&n->val, val);
        ScriptMapTree_Insert(&t->root, n);
        t->n++;
    } else {
        ScriptVariant_Assign(&n->val, val);
    }
    return TRUE;
}
#pragma thumb reset
