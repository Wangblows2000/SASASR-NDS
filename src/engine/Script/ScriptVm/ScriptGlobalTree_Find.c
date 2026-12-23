#include <nitro/types.h>
typedef struct UnkNode_0206d988 {
    u32 f0;
    struct UnkNode_0206d988 *left;
    struct UnkNode_0206d988 *right;
    struct UnkNode_0206d988 *parent;
    u32 f10;
    u32 key;
} UnkNode_0206d988;
#pragma thumb on
static inline BOOL Lt_0206d988(const u32 *a, const u32 *b) {
    return *a < *b;
}
static inline BOOL Eq_0206d988(const u32 *a, const u32 *b) {
    BOOL r = FALSE;
    if (!Lt_0206d988(a, b) && !Lt_0206d988(b, a)) {
        r = TRUE;
    }
    return r;
}
UnkNode_0206d988 *ScriptGlobalTree_Find(UnkNode_0206d988 **root, u32 *key) {
    UnkNode_0206d988 *n = *root;
    while (n != NULL) {
        if (Eq_0206d988(&n->key, key)) {
            break;
        }
        if (Lt_0206d988(&n->key, key)) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}
#pragma thumb reset
