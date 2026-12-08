#include <nitro/types.h>
typedef struct {
    s32 a;
    s32 type;
} UnkVar_0206d804;
typedef struct UnkNode_0206d804 {
    u32 f0;
    struct UnkNode_0206d804 *left;
    struct UnkNode_0206d804 *right;
    struct UnkNode_0206d804 *parent;
    UnkVar_0206d804 key;
} UnkNode_0206d804;
BOOL func_0206c6fc(UnkVar_0206d804 *a, UnkVar_0206d804 *b);
#pragma thumb on
UnkNode_0206d804 *func_0206d804(UnkNode_0206d804 **root, UnkVar_0206d804 *key) {
    UnkNode_0206d804 *n = *root;
    while (n != NULL) {
        if (!func_0206c6fc(&n->key, key) && !func_0206c6fc(key, &n->key)) {
            return n;
        }
        if (func_0206c6fc(&n->key, key)) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}
#pragma thumb reset
