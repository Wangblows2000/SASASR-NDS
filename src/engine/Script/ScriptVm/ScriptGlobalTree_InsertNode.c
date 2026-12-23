#include <nitro/types.h>
typedef struct UnkNode_0206d860 {
    u32 f0;
    struct UnkNode_0206d860 *left;
    struct UnkNode_0206d860 *right;
    struct UnkNode_0206d860 *parent;
    u32 f10;
    u32 key;
} UnkNode_0206d860;
void ScriptGlobalTree_Rebalance(UnkNode_0206d860 **root, UnkNode_0206d860 *n);
#pragma thumb on
static inline BOOL Lt_0206d860(const u32 *a, const u32 *b) {
    return *a < *b;
}
static inline BOOL Eq_0206d860(const u32 *a, const u32 *b) {
    BOOL r = FALSE;
    if (!Lt_0206d860(a, b) && !Lt_0206d860(b, a)) {
        r = TRUE;
    }
    return r;
}
BOOL ScriptGlobalTree_InsertNode(UnkNode_0206d860 **root, UnkNode_0206d860 *node) {
    UnkNode_0206d860 *cur = *root;
    if (cur == NULL) {
        *root = node;
        return TRUE;
    }
    while (cur != NULL) {
        if (Eq_0206d860(&cur->key, &node->key)) {
            return FALSE;
        }
        if (Lt_0206d860(&cur->key, &node->key)) {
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
    ScriptGlobalTree_Rebalance(root, cur);
    return TRUE;
}
#pragma thumb reset
