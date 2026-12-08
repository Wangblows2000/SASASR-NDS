#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

s32 func_0208fd10(s32);

s32 func_0208fd44(s32 id) {
    s32 i;
    if (data_0212043c.ctx == 0 || id == 0) {
        return -1;
    }
    for (i = 0; i < data_0212043c.ctx->count; i++) {
        if (id == func_0208fd10(i)) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
