// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions on
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>

typedef void (*ArrCtor)(void *);

extern "C" void func_020ea2f4(void);

#pragma thumb on

extern "C" void func_020ea574(char *block, u32 n, u32 size, ArrCtor dtor) {
    char *p;

    if (dtor != NULL) {
        try {
            p = block + n * size;
            for (; n != 0; n--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            func_020ea2f4();
        }
    }
}

#pragma thumb reset
