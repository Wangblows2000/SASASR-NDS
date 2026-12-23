// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/Runtime/cplus/exception_support.h"

extern "C" void _ZdaPv(void *p);
extern "C" void *_Znam(u32 size);

#pragma exceptions on
#pragma thumb on

extern "C" void *__cxa_vec_new(u32 n, u32 size, u32 header, ArrCtor ctor, ArrCtor dtor) {
    char *block;
    char *p;

    block = (char *)_Znam(header + n * size);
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
                vec_DestroyRange(block + header, p, size, dtor);
            }
            _ZdaPv(block);
            throw;
        }
    }
    return block + header;
}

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
#pragma exceptions reset

