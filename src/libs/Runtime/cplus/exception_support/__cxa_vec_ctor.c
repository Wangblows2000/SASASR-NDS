// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions on
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>

typedef void (*ArrCtor)(void *);

extern "C" void vec_DestroyRange(char *block, char *end, u32 size, ArrCtor dtor);

#pragma thumb on

extern "C" void __cxa_vec_ctor(char *block, u32 n, u32 size, ArrCtor ctor, ArrCtor dtor) {
    char *p;

    if (ctor != NULL) {
        if (dtor != NULL) {
            p = block;
            try {
                for (; n != 0; n--) {
                    ctor(p);
                    p += size;
                }
            } catch (...) {
                vec_DestroyRange(block, p, size, dtor);
                throw;
            }
        } else {
            for (; n != 0; n--) {
                ctor(block);
                block += size;
            }
        }
    }
}

#pragma thumb reset
