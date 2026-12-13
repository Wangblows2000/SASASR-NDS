// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

extern "C" void func_0206c650(void *v, s32 x);

extern "C" BOOL func_02069b0c(void *a, void *b, s32 type, void *d, void *out) {
    if (type == 7) {
        func_0206c650(out, 0);
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
