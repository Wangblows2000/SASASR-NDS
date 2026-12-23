#include <nitro/types.h>
#include <w10/avl.h>

#pragma thumb on

void PaletteInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp) {
    W10AvlNode *c, *b, *a, *cl, *cr;
    a = *pp;
    b = a->left;
    c = b->right;
    cl = c->left;
    cr = c->right;
    *pp = c;
    c->parent = a->parent;
    c->left = b;
    b->parent = c;
    c->right = a;
    a->parent = c;
    b->right = cl;
    if (cl != NULL) {
        cl->parent = b;
    }
    a->left = cr;
    if (cr != NULL) {
        cr->parent = a;
    }
    W10Avl_UpdateHeight(b);
    W10Avl_UpdateHeight(a);
    W10Avl_UpdateHeight(c);
}

#pragma thumb reset
