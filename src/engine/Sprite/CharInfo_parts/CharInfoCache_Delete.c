// bss: 0x0211546c-0x02115470
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Sprite/CharInfo.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Sprite/CellInfo.h"

#pragma thumb on

extern "C" {
UnkTree_0211546c sCharInfoTree = {0};
}

static inline UiObject *Find(UnkTree_0211546c *t, NameHash k) {
    UiObject *n = t->root;
    while (n != NULL) {
        u32 nk = n->current.scaleY;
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

void CharInfoCache_Delete(NameHash k) {
    UiObject *n = Find(&sCharInfoTree, k);
    if (n != NULL) {
        CharInfoTree_Remove((W10AvlTree *)&sCharInfoTree, (W10AvlNode *)n);
        _ZdlPv(n);
    }
}

}
#pragma thumb reset
