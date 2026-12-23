#include <nitro/types.h>
typedef struct UnkNode_0206d9e4 {
    u32 f0;
    struct UnkNode_0206d9e4 *left;
    struct UnkNode_0206d9e4 *right;
    struct UnkNode_0206d9e4 *parent;
} UnkNode_0206d9e4;
s32 ScriptMapTree_UpdateBalance(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 *n);
UnkNode_0206d9e4 *ScriptMapTree_RotateRight(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
UnkNode_0206d9e4 *ScriptMapTree_RotateLeftRight(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
UnkNode_0206d9e4 *ScriptMapTree_RotateLeft(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
UnkNode_0206d9e4 *ScriptMapTree_RotateRightLeft(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 **link);
#pragma thumb on
void ScriptMapTree_Rebalance(UnkNode_0206d9e4 **root, UnkNode_0206d9e4 *n) {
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
        bal = ScriptMapTree_UpdateBalance(root, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (ScriptMapTree_UpdateBalance(root, n->left) >= 0) {
                        n = ScriptMapTree_RotateRight(root, link);
                    } else {
                        n = ScriptMapTree_RotateLeftRight(root, link);
                    }
                } else {
                    if (ScriptMapTree_UpdateBalance(root, n->right) <= 0) {
                        n = ScriptMapTree_RotateLeft(root, link);
                    } else {
                        n = ScriptMapTree_RotateRightLeft(root, link);
                    }
                }
                bal = ScriptMapTree_UpdateBalance(root, n);
            }
        }
        n = n->parent;
    }
}
#pragma thumb reset
