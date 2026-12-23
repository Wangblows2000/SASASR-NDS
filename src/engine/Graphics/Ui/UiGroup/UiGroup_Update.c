// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" void UiGroup_Update(W19Group *g) {
    u32 i;
    g->shown = 0;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Hide();
        }
    }
    if (g->stopped) {
        g->OnStop();
    }
    if (g->b2 == 1 && !g->stopped) {
        g->OnShow();
    }
    g->Update();
}
#pragma thumb reset
