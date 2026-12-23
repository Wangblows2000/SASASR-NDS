#include <nitro/types.h>
typedef struct {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
} UnkMap_0206d2fc;
typedef struct {
    u32 a;
} UnkVal_0206d2fc;
u32 ScriptMapTree_GetNext(u32 n);
#pragma thumb on
void ScriptMapType_IterNext(void *self, UnkVal_0206d2fc v, u32 *it) {
    UnkMap_0206d2fc *t = (UnkMap_0206d2fc *)v.a;
    if (t->ref == 0xffff) {
        (*it)++;
    } else {
        *it = ScriptMapTree_GetNext(*it);
    }
}
#pragma thumb reset
