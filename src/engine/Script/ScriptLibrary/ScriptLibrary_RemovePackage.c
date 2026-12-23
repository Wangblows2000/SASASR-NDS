// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#undef NULL
#define NULL 0
#include "w15/tree.h"

#pragma thumb on

typedef struct { u8 pad[8]; UnkTNode_w15 *n; } UnkArg_02053fac;
extern "C" void ScriptLibrary_Remove(UnkTree_w15 *t, UnkTNode_w15 *n);

/* set iterator: member n is scalar-replaced, giving the target's register split */
struct TIter_02053fac {
    UnkTNode_w15 *n;
    void Inc() { n = TNext_w15(n); }
};

extern "C" void ScriptLibrary_RemovePackage(UnkTree_w15 *t, UnkArg_02053fac *a) {
    TIter_02053fac it;
    UnkTNode_w15 *k = a->n;
    it.n = TLeftmost_w15(t->root);
    while (it.n != NULL) {
        UnkTNode_w15 *cur = it.n;
        it.Inc();
        if (k->f18 == cur->f18) {
            ScriptLibrary_Remove(t, cur);
        }
    }
}

#pragma thumb reset
