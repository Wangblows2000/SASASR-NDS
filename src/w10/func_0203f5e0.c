#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203f5e0;

typedef struct UnkNode_0203f5e0 {
    u8 pad0[4];
    struct UnkNode_0203f5e0 *left;
    struct UnkNode_0203f5e0 *right;
    u8 padc[0x58];
    u32 key;
} UnkNode_0203f5e0;

extern UnkNode_0203f5e0 *data_02117600;

UnkNode_0203f5e0 *func_0203f5e0(UnkKey_0203f5e0 k) {
    UnkNode_0203f5e0 *n = data_02117600;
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
