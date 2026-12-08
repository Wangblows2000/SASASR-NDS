// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVar_0206cad8 {
    u32 a;
    s32 type;
};
extern "C" void func_0206c784(UnkVar_0206cad8 *v);
extern "C" void func_02053c04(void *p);
struct UnkTab_0206cad8 {
    s32 n;
    u32 f4;
    UnkVar_0206cad8 *e;
    u16 ref;
};
#pragma thumb on
extern "C" void func_0206cad8(void *self, UnkVar_0206cad8 v) {
    UnkTab_0206cad8 *t = (UnkTab_0206cad8 *)v.a;
    s32 i;
    if (t->ref != 0xffff) {
        t->ref--;
        if (*(volatile u16 *)&t->ref == 0) {
            for (i = 0; i < t->n; i++) {
                func_0206c784(&t->e[i]);
            }
            func_02053c04(t->e);
            func_02053c04(t);
        }
    }
}
#pragma thumb reset
