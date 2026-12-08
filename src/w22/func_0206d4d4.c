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
void *func_0206d804(u32 *root, UnkVar_0206d4d4 *key);
void func_0206d6ec(u32 *root, void *n);
void func_02053c04(void *p);
#pragma thumb on
BOOL func_0206d4d4(void *self, UnkVal_0206d4d4 v, UnkVar_0206d4d4 *key) {
    UnkMap_0206d4d4 *t = (UnkMap_0206d4d4 *)v.a;
    void *n;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    n = func_0206d804(&t->root, key);
    if (n != NULL) {
        func_0206d6ec(&t->root, n);
        func_02053c04(n);
        t->n--;
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
