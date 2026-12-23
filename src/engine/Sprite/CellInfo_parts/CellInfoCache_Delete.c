// bss: 0x02115468-0x0211546c
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Sprite/CellInfo.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/types.h"

#pragma thumb on

extern "C" {
UnkTree_0203de90 sCellInfoTree = {0};
}

static inline UiObject *Find(UnkTree_0203de90 *t, NameHash k) {
    UiObject *n = t->root;
    while (n != NULL) {
        u32 nk = n->mapNode.key;
        BOOL eq = FALSE;
        if (!(nk < k.hash) && !(k.hash < nk)) {
            eq = TRUE;
        }
        if (eq) {
            break;
        }
        if (nk < k.hash) {
            n = (UiObject *)n->mapNode.left;
        } else {
            n = (UiObject *)n->mapNode.height;
        }
    }
    return n;
}

extern "C" {
void _ZdlPv(void *);

void CellInfoCache_Delete(NameHash k) {
    UiObject *n = Find(&sCellInfoTree, k);
    if (n != NULL) {
        CellInfoTree_Remove((W10AvlTree *)&sCellInfoTree, (W10AvlNode *)n);
        if (n != NULL) {
            ((void (*)(UiObject *))CellInfo_dtor)(n);
            _ZdlPv(n);
        }
    }
}

}
#pragma thumb reset
