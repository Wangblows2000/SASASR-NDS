// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>
extern "C" void UiGroup_ComputeTransform(W19Group *g);
#pragma thumb on
extern "C" void UiGroup_UpdateTransform(W19Group *g) {
    u32 i;
    UiGroup_ComputeTransform(g);
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Update();
        }
    }

}
#pragma thumb reset
