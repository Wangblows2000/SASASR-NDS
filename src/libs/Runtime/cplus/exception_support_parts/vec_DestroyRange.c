// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions on
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>
#include "libs/Runtime/cplus/exception_support.h"

extern "C" void _ZSt9terminatev(void);

#pragma thumb on

extern "C" void vec_DestroyRange(char *block, char *end, u32 size, void (*dtor)(void *)) {
    try {
        while (end > block) {
            end -= size;
            dtor(end);
        }
    } catch (...) {
        _ZSt9terminatev();
    }
}

#pragma thumb reset
