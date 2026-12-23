#include <nitro/types.h>
#include "w15/tree.h"

#pragma thumb on

UnkTNode_w15 *ScriptLibrary_Find(UnkTree_w15 *t, u32 k) {
    UnkTNode_w15 *n = t->root;
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->key;
        eq = FALSE;
        if (!(nk < k) && !(k < nk)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (nk < k) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

#pragma thumb reset
