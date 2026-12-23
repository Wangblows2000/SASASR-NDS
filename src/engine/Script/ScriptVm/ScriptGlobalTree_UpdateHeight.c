#include <nitro/types.h>
typedef struct UnkNode_0206dd70 {
    s32 height;
    struct UnkNode_0206dd70 *left;
    struct UnkNode_0206dd70 *right;
} UnkNode_0206dd70;
#pragma thumb on
void ScriptGlobalTree_UpdateHeight(void *root, UnkNode_0206dd70 *n) {
    UnkNode_0206dd70 *L = n->left;
    s32 l = 0;
    s32 r = 0;
    UnkNode_0206dd70 *R = n->right;
    if (L != NULL) {
        l = L->height + 1;
    }
    if (R != NULL) {
        r = R->height + 1;
    }
    if (l > r) {
        n->height = l;
    } else {
        n->height = r;
    }
}
#pragma thumb reset
