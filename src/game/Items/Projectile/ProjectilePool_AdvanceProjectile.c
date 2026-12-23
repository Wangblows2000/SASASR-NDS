// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/mgr1f.h>

#pragma thumb on
extern "C" void ProjectilePool_AdvanceProjectile(void *p, UnkClass_Unit1f *u, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (u == 0 || !u->b49) break;
        u->v2();
    }
}
#pragma thumb reset
