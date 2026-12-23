#include <nitro/types.h>
typedef struct UnkNode_0206dd18 {
    s32 height;
    struct UnkNode_0206dd18 *left;
    struct UnkNode_0206dd18 *right;
} UnkNode_0206dd18;
#pragma thumb on
void ScriptMapTree_UpdateHeight(void *root, UnkNode_0206dd18 *n) {
    UnkNode_0206dd18 *L = n->left;
    s32 l = 0;
    s32 r = 0;
    UnkNode_0206dd18 *R = n->right;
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
