// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" void func_02061d58(W19Group *g) {
    u32 i;
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Reset();
        }
    }
    g->res->fc = (u32)func_02063c1c(data_02118bec, g->res->f4);
    g->fe4 = g->res->fc;
}
#pragma thumb reset
