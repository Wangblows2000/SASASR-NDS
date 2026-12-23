// bss: 0x02117600-0x02117604
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_02117600;

typedef struct UnkNode_02117600 {
    u8 pad0[4];
    struct UnkNode_02117600 *left;
    struct UnkNode_02117600 *right;
    u8 padc[0x64 - 0xc];
    u32 key;
} UnkNode_02117600;

typedef struct {
    UnkNode_02117600 *root;
} UnkTree_02117600;

extern "C" {
UnkTree_02117600 sPaletteInfoTree = {0};
}

static inline UnkNode_02117600 *Find(UnkTree_02117600 *t, UnkKey_02117600 k) {
    UnkNode_02117600 *n = t->root;
    while (n != NULL) {
        u32 nk = n->key;
        BOOL eq = FALSE;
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

extern "C" {
void PaletteInfoTree_Remove(void *, UnkNode_02117600 *);
void _ZdlPv(void *);

void PaletteInfoCache_Delete(UnkKey_02117600 k) {
    UnkNode_02117600 *n = Find(&sPaletteInfoTree, k);
    if (n != NULL) {
        PaletteInfoTree_Remove(&sPaletteInfoTree, n);
        _ZdlPv(n);
    }
}

}
#pragma thumb reset
