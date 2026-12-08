#include <nitro/types.h>
typedef struct UnkNode_0206d07c {
    u32 f0;
    struct UnkNode_0206d07c *left;
    struct UnkNode_0206d07c *right;
    struct UnkNode_0206d07c *parent;
} UnkNode_0206d07c;
typedef struct {
    u32 f0;
    u32 root;
    u32 f8;
    u16 ref;
} UnkMap_0206d07c;
typedef struct {
    u32 a;
} UnkVal_0206d07c;
UnkNode_0206d07c *func_0206d7b4(u32 *root);
void func_02053c04(void *p);
#pragma thumb on
void func_0206d07c(void *self, UnkVal_0206d07c v) {
    UnkMap_0206d07c *t = (UnkMap_0206d07c *)v.a;
    UnkNode_0206d07c *n;
    UnkNode_0206d07c *dead;
    if (t->ref != 0xffff) {
        (*(volatile u16 *)&t->ref)--;
        if (*(volatile u16 *)&t->ref == 0) {
            n = func_0206d7b4(&t->root);
            while (n != NULL) {
                if (n->left != NULL) {
                    n = n->left;
                } else if (n->right != NULL) {
                    n = n->right;
                } else {
                    dead = n;
                    n = n->parent;
                    func_02053c04(dead);
                    if (n != NULL) {
                        if (dead == n->left) {
                            n->left = NULL;
                        } else {
                            n->right = NULL;
                        }
                    }
                }
            }
            func_02053c04(t);
        }
    }
}
#pragma thumb reset
