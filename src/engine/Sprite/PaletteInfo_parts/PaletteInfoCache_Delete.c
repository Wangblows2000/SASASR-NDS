// bss: 0x02117600-0x02117604
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Sprite/PaletteInfo.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/types.h"
#include "engine/Sprite/CellInfo.h"

#pragma thumb on

extern "C" {
UnkTree_02117600 sPaletteInfoTree = {0};
}

static inline UiObject *Find(UnkTree_02117600 *t, NameHash k) {
    UiObject *n = t->root;
    while (n != NULL) {
        u32 nk = n->loopFrame;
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

void PaletteInfoCache_Delete(NameHash k) {
    UiObject *n = Find(&sPaletteInfoTree, k);
    if (n != NULL) {
        PaletteInfoTree_Remove((W10AvlTree *)&sPaletteInfoTree, (W10AvlNode *)n);
        _ZdlPv(n);
    }
}

}
#pragma thumb reset
