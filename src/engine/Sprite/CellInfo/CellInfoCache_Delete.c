// bss: 0x02115468-0x0211546c
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203de90;

typedef struct UnkNode_0203de90 {
    u8 pad0[4];
    struct UnkNode_0203de90 *left;
    struct UnkNode_0203de90 *right;
    u8 padc[8];
    u32 key;
} UnkNode_0203de90;

typedef struct {
    UnkNode_0203de90 *root;
} UnkTree_0203de90;

extern "C" {
UnkTree_0203de90 sCellInfoTree = {0};
}

static inline UnkNode_0203de90 *Find(UnkTree_0203de90 *t, UnkKey_0203de90 k) {
    UnkNode_0203de90 *n = t->root;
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
void CellInfoTree_Remove(void *, UnkNode_0203de90 *);
void CellInfo_dtor(UnkNode_0203de90 *);
void _ZdlPv(void *);

void CellInfoCache_Delete(UnkKey_0203de90 k) {
    UnkNode_0203de90 *n = Find(&sCellInfoTree, k);
    if (n != NULL) {
        CellInfoTree_Remove(&sCellInfoTree, n);
        if (n != NULL) {
            CellInfo_dtor(n);
            _ZdlPv(n);
        }
    }
}

}
#pragma thumb reset
