#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

BOOL func_02090e28(void);
u32 func_020909ac(void);
s32 func_0207534c(u32, void *);
BOOL func_020a35f0(u32, s32);
void func_020a3648(u32, s32);
void func_020d5174(void *, u32, u32);

void func_0208f8f4(void *a0) {
    s32 id;
    if (data_0212043c.ctx && func_02090e28() && func_020909ac()) {
        id = func_0207534c(func_020909ac(), a0);
        if (id != 0 && id != -1 && func_020a35f0(data_0212043c.ctx->unk4, id)) {
            func_020a3648(data_0212043c.ctx->unk4, id);
        }
    }
    func_020d5174(a0, 0, 12);
}

#pragma thumb reset
