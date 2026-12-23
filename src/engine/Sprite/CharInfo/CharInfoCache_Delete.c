// bss: 0x0211546c-0x02115470
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0211546c;

typedef struct UnkNode_0211546c {
    u8 pad0[4];
    struct UnkNode_0211546c *left;
    struct UnkNode_0211546c *right;
    u8 padc[0x48 - 0xc];
    u32 key;
} UnkNode_0211546c;

typedef struct {
    UnkNode_0211546c *root;
} UnkTree_0211546c;

extern "C" {
UnkTree_0211546c sCharInfoTree = {0};
}

static inline UnkNode_0211546c *Find(UnkTree_0211546c *t, UnkKey_0211546c k) {
    UnkNode_0211546c *n = t->root;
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
void CharInfoTree_Remove(void *, UnkNode_0211546c *);
void _ZdlPv(void *);

void CharInfoCache_Delete(UnkKey_0211546c k) {
    UnkNode_0211546c *n = Find(&sCharInfoTree, k);
    if (n != NULL) {
        CharInfoTree_Remove(&sCharInfoTree, n);
        _ZdlPv(n);
    }
}

}
#pragma thumb reset
