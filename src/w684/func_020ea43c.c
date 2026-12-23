// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions on
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>

extern "C" void func_020ea2f4(void);

#pragma thumb on

extern "C" void func_020ea43c(char *block, char *end, u32 size, void (*dtor)(void *)) {
    try {
        while (end > block) {
            end -= size;
            dtor(end);
        }
    } catch (...) {
        func_020ea2f4();
    }
}

#pragma thumb reset
