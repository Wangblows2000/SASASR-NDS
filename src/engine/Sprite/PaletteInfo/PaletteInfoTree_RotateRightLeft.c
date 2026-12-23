#include <nitro/types.h>
#include <w10/avl.h>

#pragma thumb on

void PaletteInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp) {
    W10AvlNode *c, *a, *b, *cl, *cr;
    a = *pp;
    b = a->right;
    c = b->left;
    cl = c->left;
    cr = c->right;
    *pp = c;
    c->parent = a->parent;
    c->left = a;
    a->parent = c;
    c->right = b;
    b->parent = c;
    a->right = cl;
    if (cl != NULL) {
        cl->parent = a;
    }
    b->left = cr;
    if (cr != NULL) {
        cr->parent = b;
    }
    W10Avl_UpdateHeight(a);
    W10Avl_UpdateHeight(b);
    W10Avl_UpdateHeight(c);
}

#pragma thumb reset
