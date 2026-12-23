#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d678;
typedef struct UnkNode_0206d678 {
    u32 f0;
    struct UnkNode_0206d678 *left;
    struct UnkNode_0206d678 *right;
    struct UnkNode_0206d678 *parent;
    UnkVar_0206d678 key;
} UnkNode_0206d678;
BOOL ScriptVariant_Less(UnkVar_0206d678 *a, UnkVar_0206d678 *b);
void ScriptMapTree_Rebalance(UnkNode_0206d678 **root, UnkNode_0206d678 *n);
#pragma thumb on
BOOL ScriptMapTree_InsertNode(UnkNode_0206d678 **root, UnkNode_0206d678 *node) {
    UnkVar_0206d678 *key;
    UnkNode_0206d678 *cur = *root;
    if (cur == NULL) {
        *root = node;
        return TRUE;
    }
    while (cur != NULL) {
        key = &node->key;
        if (!ScriptVariant_Less(&cur->key, key) && !ScriptVariant_Less(key, &cur->key)) {
            return FALSE;
        }
        if (ScriptVariant_Less(&cur->key, key)) {
            if (cur->right != NULL) {
                cur = cur->right;
            } else {
                cur->right = node;
                node->parent = cur;
                break;
            }
        } else {
            if (cur->left != NULL) {
                cur = cur->left;
            } else {
                cur->left = node;
                node->parent = cur;
                break;
            }
        }
    }
    ScriptMapTree_Rebalance(root, cur);
    return TRUE;
}
#pragma thumb reset
