#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

u32 func_020909ac(void);
s32 func_0207534c(u32, void *);

s32 func_0208fd10(s32 i) {
    u8 *items = data_0212043c.ctx->items;
    s32 r;
    if (items == 0) {
        return 0;
    }
    r = func_0207534c(func_020909ac(), items + i * 12);
    if (r != 0 && r != -1) {
        return r;
    }
    return 0;
}

#pragma thumb reset
