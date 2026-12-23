#include <nitro/types.h>
#include <w10/avl.h>

#pragma thumb on

void CellInfoTree_Rebalance(W10AvlTree *, W10AvlNode *);

BOOL CellInfoTree_Insert(W10AvlTree *t, W10AvlNode *node) {
    W10AvlNode *n = t->root;
    if (n == NULL) {
        t->root = node;
        return TRUE;
    }
    while (n != NULL) {
        BOOL eq;
        u32 nk;
        u32 k;
        k = *(volatile u32 *)&node->key;
        nk = n->key;
        eq = FALSE;
        if (!(nk < k) && !(k < nk)) {
            eq = TRUE;
        }
        if (eq) {
            return FALSE;
        }
        if (nk < k) {
            if (n->right != NULL) {
                n = n->right;
            } else {
                n->right = node;
                node->parent = n;
                break;
            }
        } else {
            if (n->left != NULL) {
                n = n->left;
            } else {
                n->left = node;
                node->parent = n;
                break;
            }
        }
    }
    CellInfoTree_Rebalance(t, n);
    return TRUE;
}

#pragma thumb reset
