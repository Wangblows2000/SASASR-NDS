// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" void UiGroup_ReplaceFont(W19Group *g, u32 a, u32 b) {
    u32 i;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Notify(a, b);
        }
    }
}
#pragma thumb reset
