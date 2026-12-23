// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions on
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>

typedef void (*ArrCtor)(void *);

extern "C" void *func_02038338(u32 size);
extern "C" void func_02038350(void *p);
extern "C" void func_020ea43c(char *block, char *end, u32 size, ArrCtor dtor);

#pragma thumb on

extern "C" void *func_020ea474(u32 n, u32 size, u32 header, ArrCtor ctor, ArrCtor dtor) {
    char *block;
    char *p;

    block = (char *)func_02038338(header + n * size);
    if (block == NULL) {
        return NULL;
    }
    if (header != 0) {
        *(u32 *)(block + header - 4) = n;
        if (header >= 8) {
            *(u32 *)(block + header - 8) = size;
        }
    }
    if (ctor != NULL) {
        p = block + header;
        try {
            for (; n != 0; n--) {
                ctor(p);
                p += size;
            }
        } catch (...) {
            if (dtor != NULL) {
                func_020ea43c(block + header, p, size, dtor);
            }
            func_02038350(block);
            throw;
        }
    }
    return block + header;
}

#pragma thumb reset
