// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/group.h>
extern "C" void func_02061cc4(W19Copy *d, const void *s);
#pragma thumb on
extern "C" void func_02062418(W19Group *g) {
    u32 i;

    for (i = 0; i < g->res->count; i++) {
        W19Child *c = g->children[i];
        if (c != NULL) {
            c->Fail();
        }
    }
    g->fc8 = 0;
    g->stopped = 0;
    func_02061cc4(&g->f30, func_020627bc(g->fd4, 0));
    g->f68 = 0;
    g->fcf = 0;
    g->shown = 1;
    g->fcc = g->f30.f1e;
    g->Update();
    g->OnShow();
}
#pragma thumb reset
