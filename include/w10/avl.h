#ifndef W10_AVL_H
#define W10_AVL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W10AvlNode {
    s32 height;                 /* 0x00 */
    struct W10AvlNode *left;    /* 0x04 */
    struct W10AvlNode *right;   /* 0x08 */
    struct W10AvlNode *parent;  /* 0x0c */
    u8 pad10[4];
    u32 key;                    /* 0x14 */
} W10AvlNode;

typedef struct W10AvlTree {
    W10AvlNode *root;
} W10AvlTree;

static inline void W10Avl_UpdateHeight(W10AvlNode *n) {
    W10AvlNode *l = n->left;
    s32 lh = 0;
    s32 rh = 0;
    W10AvlNode *r = n->right;
    if (l != NULL) {
        lh = l->height + 1;
    }
    if (r != NULL) {
        rh = r->height + 1;
    }
    if (lh > rh) {
        n->height = lh;
    } else {
        n->height = rh;
    }
}

#ifdef __cplusplus
}
#endif
#endif
