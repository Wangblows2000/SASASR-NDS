#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203e3d8;

typedef struct UnkNode_0203e3d8 {
    u8 pad0[4];
    struct UnkNode_0203e3d8 *left;
    struct UnkNode_0203e3d8 *right;
    u8 padc[0x3c];
    u32 key;
} UnkNode_0203e3d8;

extern UnkNode_0203e3d8 *sCharInfoTree;

UnkNode_0203e3d8 *CharInfoCache_Find(UnkKey_0203e3d8 k) {
    UnkNode_0203e3d8 *n = sCharInfoTree;
    while (n != NULL) {
        BOOL eq;
        u32 nk = n->key;
        eq = FALSE;
        if (!(nk < k.v) && !(k.v < nk)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (nk < k.v) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

#pragma thumb reset
