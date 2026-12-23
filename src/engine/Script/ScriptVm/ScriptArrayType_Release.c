// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVar_0206cad8 {
    u32 a;
    s32 type;
};
extern "C" void ScriptVariant_dtor(UnkVar_0206cad8 *v);
extern "C" void ScriptHeap_Free(void *p);
struct UnkTab_0206cad8 {
    s32 n;
    u32 f4;
    UnkVar_0206cad8 *e;
    u16 ref;
};
#pragma thumb on
extern "C" void ScriptArrayType_Release(void *self, UnkVar_0206cad8 v) {
    UnkTab_0206cad8 *t = (UnkTab_0206cad8 *)v.a;
    s32 i;
    if (t->ref != 0xffff) {
        t->ref--;
        if (*(volatile u16 *)&t->ref == 0) {
            for (i = 0; i < t->n; i++) {
                ScriptVariant_dtor(&t->e[i]);
            }
            ScriptHeap_Free(t->e);
            ScriptHeap_Free(t);
        }
    }
}
#pragma thumb reset
