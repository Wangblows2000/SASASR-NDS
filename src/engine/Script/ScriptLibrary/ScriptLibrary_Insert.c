#include <nitro/types.h>
#include "w15/tree.h"

#pragma thumb on

void ScriptLibrary_Rebalance(UnkTree_w15 *t, UnkTNode_w15 *n);

BOOL ScriptLibrary_Insert(UnkTree_w15 *t, UnkTNode_w15 *nn) {
    UnkTNode_w15 *n = t->root;
    if (n == NULL) {
        t->root = nn;
        return TRUE;
    }
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->key;
        eq = FALSE;
        if (!(nk < nn->key) && !(nn->key < nk)) {
            eq = TRUE;
        }
        if (eq) {
            return FALSE;
        }
        if (nk < nn->key) {
            if (n->right != NULL) {
                n = n->right;
            } else {
                n->right = nn;
                nn->parent = n;
                break;
            }
        } else {
            if (n->left != NULL) {
                n = n->left;
            } else {
                n->left = nn;
                nn->parent = n;
                break;
            }
        }
    }
    ScriptLibrary_Rebalance(t, n);
    return TRUE;
}

#pragma thumb reset
