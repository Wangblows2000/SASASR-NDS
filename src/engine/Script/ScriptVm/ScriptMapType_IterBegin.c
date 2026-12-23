#include <nitro/types.h>
typedef struct {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
} UnkMap_0206d2d0;
typedef struct {
    u32 a;
} UnkVal_0206d2d0;
void *ScriptMapTree_GetFirst(u32 *root);
#pragma thumb on
void *ScriptMapType_IterBegin(void *self, UnkVal_0206d2d0 v) {
    UnkMap_0206d2d0 *t = (UnkMap_0206d2d0 *)v.a;
    if (t->ref == 0xffff) {
        return NULL;
    }
    return ScriptMapTree_GetFirst(&t->root);
}
#pragma thumb reset
