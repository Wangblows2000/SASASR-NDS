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
UnkNode_0206d448 *func_0206d804(u32 *root, UnkVar_0206d448 *key);
void func_0206d664(u32 *root, UnkNode_0206d448 *n);
void *func_02053b88(u32 size, u32 flags);
void *func_02038334(u32 size, void *p);
void func_0206c61c(UnkVar_0206d448 *dst, UnkVar_0206d448 *src);
#pragma thumb on
BOOL func_0206d448(void *self, UnkVal_0206d448 v, UnkVar_0206d448 *key, UnkVar_0206d448 *val) {
    UnkMap_0206d448 *t = (UnkMap_0206d448 *)v.a;
    UnkNode_0206d448 *n;
    UnkNode_0206d448 *p;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    n = func_0206d804(&t->root, key);
    if (n == NULL) {
        n = (UnkNode_0206d448 *)func_02053b88(0x20, 0);
        p = (UnkNode_0206d448 *)func_02038334(0x20, n);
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
        func_0206c61c(&n->key, key);
        func_0206c61c(&n->val, val);
        func_0206d664(&t->root, n);
        t->n++;
    } else {
        func_0206c61c(&n->val, val);
    }
    return TRUE;
}
#pragma thumb reset
