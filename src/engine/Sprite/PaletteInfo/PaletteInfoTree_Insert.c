#include <nitro/types.h>

typedef struct UnkStruct_0203f61c {
    s32 height;
    struct UnkStruct_0203f61c *left;
    struct UnkStruct_0203f61c *right;
    struct UnkStruct_0203f61c *parent;
    u8 pad10[0x54];
    u32 key;
} UnkStruct_0203f61c;

typedef struct UnkTree_0203f61c {
    UnkStruct_0203f61c *root;
} UnkTree_0203f61c;

void PaletteInfoTree_Rebalance(UnkTree_0203f61c *, UnkStruct_0203f61c *);

#pragma thumb on

BOOL PaletteInfoTree_Insert(UnkTree_0203f61c *t, UnkStruct_0203f61c *node) {
    UnkStruct_0203f61c *n = t->root;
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
    PaletteInfoTree_Rebalance(t, n);
    return TRUE;
}

#pragma thumb reset
