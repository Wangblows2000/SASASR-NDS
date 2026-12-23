#include <nitro/types.h>
#include <w10/avl.h>

#pragma thumb on

/* right-left double rotation at *pp */
void ScriptLibrary_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp) {
    W10AvlNode *m, *top, *r, *ml, *mr;
    top = *pp;
    r = top->right;
    m = r->left;
    ml = m->left;
    mr = m->right;
    *pp = m;
    m->parent = top->parent;
    m->left = top;
    top->parent = m;
    m->right = r;
    r->parent = m;
    top->right = ml;
    if (ml != NULL) {
        ml->parent = top;
    }
    r->left = mr;
    if (mr != NULL) {
        mr->parent = r;
    }
    W10Avl_UpdateHeight(top);
    W10Avl_UpdateHeight(r);
    W10Avl_UpdateHeight(m);
}

#pragma thumb reset
