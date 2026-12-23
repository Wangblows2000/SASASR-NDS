#include <nitro/types.h>
typedef struct UnkNode_0206d7c8 {
    u32 f0;
    struct UnkNode_0206d7c8 *left;
    struct UnkNode_0206d7c8 *right;
    struct UnkNode_0206d7c8 *parent;
} UnkNode_0206d7c8;
#pragma thumb on
UnkNode_0206d7c8 *ScriptMapTree_GetNext(UnkNode_0206d7c8 *n) {
    UnkNode_0206d7c8 *p;
    if (n->right != NULL) {
        n = n->right;
        while (n != NULL) {
            if (n->left == NULL) {
                break;
            }
            n = n->left;
        }
        return n;
    }
    if (n->parent != NULL) {
        while (n->parent != NULL) {
            p = n->parent;
            if (p->left == n) {
                return p;
            }
            n = p;
        }
    }
    return NULL;
}
#pragma thumb reset
