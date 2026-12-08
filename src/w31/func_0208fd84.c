#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

u64 func_020d7dd8(void);

void func_0208fd84(void) {
    if (data_0212043c.ctx) {
        data_0212043c.ctx->unk8 = 0;
        *(u64 *)&data_0212043c.ctx->unkC = func_020d7dd8();
    }
}

#pragma thumb reset
