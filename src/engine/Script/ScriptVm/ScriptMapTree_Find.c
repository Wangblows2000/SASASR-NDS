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
BOOL ScriptVariant_Less(UnkVar_0206d804 *a, UnkVar_0206d804 *b);
#pragma thumb on
UnkNode_0206d804 *ScriptMapTree_Find(UnkNode_0206d804 **root, UnkVar_0206d804 *key) {
    UnkNode_0206d804 *n = *root;
    while (n != NULL) {
        if (!ScriptVariant_Less(&n->key, key) && !ScriptVariant_Less(key, &n->key)) {
            return n;
        }
        if (ScriptVariant_Less(&n->key, key)) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}
#pragma thumb reset
