// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" void UiGroup_Init(W19Group *g) {
    W19Child *prev = 0;
    u32 i;
    for (i = 0; i < g->res->count; i++) {
        UiObjectRegistry_Create(gUiObjects, g->res->keys[i], g->fd0->fc, g->mode);
        g->children[i] = (W19Child *)UiObjectRegistry_Find(gUiObjects, g->res->keys[i]);
        if (prev != NULL) {
            prev->ff4 = g->children[i];
        }
        prev = g->children[i];
        if (prev != NULL) {
            prev->fd8 = g;
        }
    }
}
#pragma thumb reset
