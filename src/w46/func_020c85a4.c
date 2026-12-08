#include <nitro/types.h>
#include <w46/strm.h>

#pragma thumb on

void func_020c85a4(UnkStrm_02127200 *e) {
    if (e->handle != 0) {
        *e->handle = 0;
        e->handle = 0;
    }
    e->b0 = 0;
    e->b2 = 0;
    e->b1 = 0;
}

#pragma thumb reset
