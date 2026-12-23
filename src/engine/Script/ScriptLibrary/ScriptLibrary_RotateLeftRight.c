#include <nitro/types.h>
#include <w10/avl.h>

#pragma thumb on

/* left-right double rotation at *pp */
void ScriptLibrary_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp) {
    W10AvlNode *m, *l, *top, *ml, *mr;
    top = *pp;
    l = top->left;
    m = l->right;
    ml = m->left;
    mr = m->right;
    *pp = m;
    m->parent = top->parent;
    m->left = l;
    l->parent = m;
    m->right = top;
    top->parent = m;
    l->right = ml;
    if (ml != NULL) {
        ml->parent = l;
    }
    top->left = mr;
    if (mr != NULL) {
        mr->parent = top;
    }
    W10Avl_UpdateHeight(l);
    W10Avl_UpdateHeight(top);
    W10Avl_UpdateHeight(m);
}

#pragma thumb reset
