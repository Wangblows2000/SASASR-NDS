#include <nitro/types.h>
typedef struct UnkNode_0206db68 {
    u32 f0;
    struct UnkNode_0206db68 *left;
    struct UnkNode_0206db68 *right;
    struct UnkNode_0206db68 *parent;
} UnkNode_0206db68;
s32 ScriptGlobalTree_UpdateBalance(UnkNode_0206db68 **root, UnkNode_0206db68 *n);
UnkNode_0206db68 *ScriptGlobalTree_RotateRight(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
UnkNode_0206db68 *ScriptGlobalTree_RotateLeftRight(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
UnkNode_0206db68 *ScriptGlobalTree_RotateLeft(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
UnkNode_0206db68 *ScriptGlobalTree_RotateRightLeft(UnkNode_0206db68 **root, UnkNode_0206db68 **link);
#pragma thumb on
void ScriptGlobalTree_Rebalance(UnkNode_0206db68 **root, UnkNode_0206db68 *n) {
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
        bal = ScriptGlobalTree_UpdateBalance(root, n);
        if (bal < -1 || bal > 1) {
            while (bal < -1 || bal > 1) {
                if (bal > 1) {
                    if (ScriptGlobalTree_UpdateBalance(root, n->left) >= 0) {
                        n = ScriptGlobalTree_RotateRight(root, link);
                    } else {
                        n = ScriptGlobalTree_RotateLeftRight(root, link);
                    }
                } else {
                    if (ScriptGlobalTree_UpdateBalance(root, n->right) <= 0) {
                        n = ScriptGlobalTree_RotateLeft(root, link);
                    } else {
                        n = ScriptGlobalTree_RotateRightLeft(root, link);
                    }
                }
                bal = ScriptGlobalTree_UpdateBalance(root, n);
            }
        }
        n = n->parent;
    }
}
#pragma thumb reset
