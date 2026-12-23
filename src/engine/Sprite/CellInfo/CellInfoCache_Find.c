#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203def0;

typedef struct UnkNode_0203def0 {
    u8 pad0[4];
    struct UnkNode_0203def0 *left;
    struct UnkNode_0203def0 *right;
    u8 padc[8];
    u32 key;
} UnkNode_0203def0;

extern UnkNode_0203def0 *sCellInfoTree;

UnkNode_0203def0 *CellInfoCache_Find(UnkKey_0203def0 k) {
    UnkNode_0203def0 *n = sCellInfoTree;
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
