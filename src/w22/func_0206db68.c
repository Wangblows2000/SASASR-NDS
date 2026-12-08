#include <nitro/types.h>
typedef struct UnkNode_0206db68 {
    u32 f0;
    struct UnkNode_0206db68 *left;
    struct UnkNode_0206db68 *right;
    struct UnkNode_0206db68 *parent;
} UnkNode_0206db68;
s32 func_0206dd44(UnkNode_0206db68 **root, UnkNode_0206db68 *n);
UnkNode_0206db68 *func_0206dbfc(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
UnkNode_0206db68 *func_0206dc5c(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
UnkNode_0206db68 *func_0206dc2c(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
UnkNode_0206db68 *func_0206dca4(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
#pragma thumb on
void func_0206db68(UnkNode_0206db68 **root, UnkNode_0206db68 *n) {
    UnkNode_0206db68 **link;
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
        bal = func_0206dd44(root, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (func_0206dd44(root, n->left) >= 0) {
                        n = func_0206dbfc(root, link);
                    } else {
                        n = func_0206dc5c(root, link);
                    }
                } else {
                    if (func_0206dd44(root, n->right) <= 0) {
                        n = func_0206dc2c(root, link);
                    } else {
                        n = func_0206dca4(root, link);
                    }
                }
                bal = func_0206dd44(root, n);
            }
        }
        n = n->parent;
    }
}
#pragma thumb reset
