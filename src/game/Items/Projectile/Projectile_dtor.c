// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/dtor1cc.h>

#pragma thumb on
extern "C" UnkStruct_0201cc14 *Projectile_dtor(UnkStruct_0201cc14 *p) {
    Dtor_0201cc14(p);
    return p;
}
#pragma thumb reset
