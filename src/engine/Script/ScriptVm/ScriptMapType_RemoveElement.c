#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d4d4;
typedef struct {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
} UnkMap_0206d4d4;
typedef struct {
    u32 a;
} UnkVal_0206d4d4;
void *ScriptMapTree_Find(u32 *root, UnkVar_0206d4d4 *key);
void ScriptMapTree_Remove(u32 *root, void *n);
void ScriptHeap_Free(void *p);
#pragma thumb on
BOOL ScriptMapType_RemoveElement(void *self, UnkVal_0206d4d4 v, UnkVar_0206d4d4 *key) {
    UnkMap_0206d4d4 *t = (UnkMap_0206d4d4 *)v.a;
    void *n;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    n = ScriptMapTree_Find(&t->root, key);
    if (n != NULL) {
        ScriptMapTree_Remove(&t->root, n);
        ScriptHeap_Free(n);
        t->n--;
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
