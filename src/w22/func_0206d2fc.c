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
u32 func_0206d7c8(u32 n);
#pragma thumb on
void func_0206d2fc(void *self, UnkVal_0206d2fc v, u32 *it) {
    UnkMap_0206d2fc *t = (UnkMap_0206d2fc *)v.a;
    if (t->ref == 0xffff) {
        (*it)++;
    } else {
        *it = func_0206d7c8(*it);
    }
}
#pragma thumb reset
