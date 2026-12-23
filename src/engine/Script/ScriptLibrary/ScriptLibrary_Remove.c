#include <nitro/types.h>
#include <w10/avl.h>

void ScriptLibrary_Rebalance(W10AvlTree *t, W10AvlNode *n);

#pragma thumb on
static inline W10AvlNode *Rightmost(W10AvlNode *n) {
    W10AvlNode *r;
    while (n != NULL) {
        r = n->right;
        if (r == NULL) {
            break;
        }
        n = r;
    }
    return n;
}

BOOL ScriptLibrary_Remove(W10AvlTree *t, W10AvlNode *n) {
    W10AvlNode **link;
    BOOL both;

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
    both = FALSE;
    if (n->left != NULL && n->right != NULL) {
        both = TRUE;
    }
    if (both) {
        W10AvlNode *m = Rightmost(n->left);
        if (m == n->left) {
            *link = m;
            m->parent = n->parent;
            m->right = n->right;
            if (m->right != NULL) {
                m->right->parent = m;
            }
            ScriptLibrary_Rebalance(t, m);
        } else {
            W10AvlNode *p = m->parent;
            p->right = m->left;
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
            ScriptLibrary_Rebalance(t, p);
        }
    } else {
        if (n->left != NULL) {
            *link = n->left;
            n->left->parent = n->parent;
            ScriptLibrary_Rebalance(t, n->parent);
        } else if (n->right != NULL) {
            *link = n->right;
            n->right->parent = n->parent;
            ScriptLibrary_Rebalance(t, n->parent);
        } else {
            *link = NULL;
            ScriptLibrary_Rebalance(t, n->parent);
        }
    }
    n->left = NULL;
    n->right = NULL;
    n->parent = NULL;
    n->height = 0;
    return TRUE;
}
#pragma thumb reset
