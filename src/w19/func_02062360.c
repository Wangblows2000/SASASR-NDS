// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>

#pragma thumb on
extern "C" void func_02062360(W19Group *g, u32 a) {
    u32 i;
    g->b0 = 1;
    if (a) {
        for (i = 0; i < g->res->count; i++) {
            W19Child *c = g->children[i];
            if (c != NULL) {
                c->SetA(a);
            }
        }
    }
    g->b0 = 1;
}
#pragma thumb reset
