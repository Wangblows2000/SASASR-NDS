#include <nitro/types.h>
#include "w57/resalloc.h"

#pragma thumb on
s32 func_0205630c(u32 size, u32 align) {
    UnkRes_w16 *r = data_02118b2c.f14;
    if (r != NULL) {
        return ResAlloc_w57(r, size, align);
    }
    return 0;
}
#pragma thumb reset
