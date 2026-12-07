#ifndef W15_TREE_H
#define W15_TREE_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* binary tree keyed by u32 at +0x10 (0x2054xxx set container) */
typedef struct UnkTNode_w15 {
    u8 pad0[4];
    struct UnkTNode_w15 *left;    /* 0x04 */
    struct UnkTNode_w15 *right;   /* 0x08 */
    struct UnkTNode_w15 *parent;  /* 0x0c */
    u32 key;                      /* 0x10 */
    u32 f14;
    u32 f18;
} UnkTNode_w15;

typedef struct UnkTree_w15 {
    UnkTNode_w15 *root;
} UnkTree_w15;

static inline UnkTNode_w15 *TLeftmost_w15(UnkTNode_w15 *n) {
    UnkTNode_w15 *l;
    while (n != NULL) {
        l = n->left;
        if (l == NULL) {
            break;
        }
        n = l;
    }
    return n;
}

static inline UnkTNode_w15 *TNext_w15(UnkTNode_w15 *n) {
    UnkTNode_w15 *p;
    if (n->right != NULL) {
        return TLeftmost_w15(n->right);
    }
    if (n->parent != NULL) {
        while (n->parent != NULL) {
            p = n->parent;
            if (p->left == n) {
                return p;
            }
            n = p;
        }
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
#endif
