#include <nitro/types.h>
typedef struct UnkNode_0206dd44 {
    s32 height;
    struct UnkNode_0206dd44 *left;
    struct UnkNode_0206dd44 *right;
} UnkNode_0206dd44;
#pragma thumb on
s32 ScriptGlobalTree_UpdateBalance(void *root, UnkNode_0206dd44 *n) {
    UnkNode_0206dd44 *L = n->left;
    s32 l = 0;
    s32 r = 0;
    UnkNode_0206dd44 *R = n->right;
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
    return l - r;
}
#pragma thumb reset
