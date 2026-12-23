#include <nitro/types.h>
#include <w10/avl.h>

void PaletteInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n);

#pragma thumb on

BOOL PaletteInfoTree_Remove(W10AvlTree *t, W10AvlNode *n)
{
    W10AvlNode **link;
    W10AvlNode *m;
    W10AvlNode *mp;
    BOOL two;

    if (n == NULL) {
        return FALSE;
    }
    if (n->parent != NULL) {
        if (n->parent->left == n) {
            link = &n->parent->left;
        } else {
            link = &n->parent->right;
        }
    } else {
        if (t->root != n) {
            return FALSE;
        }
        link = &t->root;
    }
    two = FALSE;
    if (n->left != NULL && n->right != NULL) {
        two = TRUE;
    }
    if (two) {
        m = n->left;
        while (m != NULL) {
            mp = m->right;
            if (mp == NULL) {
                break;
            }
            m = mp;
        }
        if (m == n->left) {
            *link = m;
            m->parent = n->parent;
            m->right = n->right;
            if (m->right != NULL) {
                m->right->parent = m;
            }
            PaletteInfoTree_Rebalance(t, m);
        } else {
            mp = m->parent;
            mp->right = m->left;
            if (m->left != NULL) {
                m->left->parent = m->parent;
            }
            *link = m;
            m->parent = n->parent;
            m->left = n->left;
            if (m->left != NULL) {
                m->left->parent = m;
            }
            m->right = n->right;
            if (m->right != NULL) {
                m->right->parent = m;
            }
            PaletteInfoTree_Rebalance(t, mp);
        }
    } else {
        if (n->left != NULL) {
            *link = n->left;
            n->left->parent = n->parent;
            PaletteInfoTree_Rebalance(t, n->parent);
        } else if (n->right != NULL) {
            *link = n->right;
            n->right->parent = n->parent;
            PaletteInfoTree_Rebalance(t, n->parent);
        } else {
            *link = NULL;
            PaletteInfoTree_Rebalance(t, n->parent);
        }
    }
    n->left = NULL;
    n->right = NULL;
    n->parent = NULL;
    n->height = 0;
    return TRUE;
}

#pragma thumb reset
