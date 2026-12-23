#include <nitro/types.h>
typedef struct UnkNode_0206dcec {
    s32 height;
    struct UnkNode_0206dcec *left;
    struct UnkNode_0206dcec *right;
} UnkNode_0206dcec;
#pragma thumb on
s32 ScriptMapTree_UpdateBalance(void *root, UnkNode_0206dcec *n) {
    UnkNode_0206dcec *L = n->left;
    s32 l = 0;
    s32 r = 0;
    UnkNode_0206dcec *R = n->right;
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
