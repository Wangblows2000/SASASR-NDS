// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>
extern "C" void func_0206202c(W19Group *g);
#pragma thumb on
extern "C" void func_020624ec(W19Group *g) {
    u32 i;
    func_0206202c(g);
    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Update();
        }
    }

}
#pragma thumb reset
