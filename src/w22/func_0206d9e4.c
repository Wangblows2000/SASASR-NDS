#include <nitro/types.h>
typedef struct UnkNode_0206d9e4 {
    u32 f0;
    struct UnkNode_0206d9e4 *left;
    struct UnkNode_0206d9e4 *right;
    struct UnkNode_0206d9e4 *parent;
} UnkNode_0206d9e4;
s32 func_0206dcec(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 *n);
UnkNode_0206d9e4 *func_0206da78(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
UnkNode_0206d9e4 *func_0206dad8(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
UnkNode_0206d9e4 *func_0206daa8(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
UnkNode_0206d9e4 *func_0206db20(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
#pragma thumb on
void func_0206d9e4(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 *n) {
    UnkNode_0206d9e4 **link;
    s32 bal;
    while (n != NULL) {
        if (n->parent != NULL) {
            if (n->parent->left == n) {
                link = &n->parent->left;
            } else {
                link = &n->parent->right;
            }
        } else {
            link = root;
        }
        bal = func_0206dcec(root, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (func_0206dcec(root, n->left) >= 0) {
                        n = func_0206da78(root, link);
                    } else {
                        n = func_0206dad8(root, link);
                    }
                } else {
                    if (func_0206dcec(root, n->right) <= 0) {
                        n = func_0206daa8(root, link);
                    } else {
                        n = func_0206db20(root, link);
                    }
                }
                bal = func_0206dcec(root, n);
            }
        }
        n = n->parent;
    }
}
#pragma thumb reset
