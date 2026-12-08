#include <nitro/types.h>
#include "w45/fs.h"

#pragma thumb on

u32 func_020cb410(W45File *f) {
    u32 v = 0;
    u32 tmp;
    if (!func_020cc30c(f, &v)) {
        f->arg = &tmp;
        tmp = 0;
        if (func_020caae4(f, 0x10, TRUE)) {
            v = tmp;
        }
    }
    return v;
}

#pragma thumb reset
