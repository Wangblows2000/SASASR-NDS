#include <nitro/types.h>
#include "w57/resalloc.h"

extern char data_021091ec[];

#pragma thumb on
s32 func_020563f4(u32 size, u32 align) {
    UnkRes_w16 *r = data_02118b2c.f4;
    if (r != NULL) {
        func_02028d7c(data_021091ec, size, r->f8 - (r->fc - r->f4));
        return ResAlloc_w57(data_02118b2c.f4, size, align);
    }
    return 0;
}
#pragma thumb reset
