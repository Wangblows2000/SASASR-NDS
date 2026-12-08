#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

extern u8 data_02121b90[];

W39Ctx *func_020b5490(void);
void func_020d72bc(void *m);
void func_020d72f8(void *m);
int func_020b5d08(int f, W39Ctx *ctx, const void *src1, int n1, const void *src2, int n2);
void func_020b6154(void *a, W39Ctx *ctx, u16 n, int z);

int func_020b5c1c(void *a, const void *src1, int n1, const void *src2, int n2) {
    int en = func_020d83fc();
    W39Ctx *ctx;
    int n;
    if (func_020b5490() == 0) {
        func_020d8410(en);
        return -1;
    }
    func_020d72bc(data_02121b90);
    ctx = func_020b5490();
    if (ctx == 0) {
        func_020d72f8(data_02121b90);
        func_020d8410(en);
        return -1;
    }
    if (ctx->state != 9 || ctx->f12dd == 1) {
        func_020d72f8(data_02121b90);
        func_020d8410(en);
        return -4;
    }
    n = func_020b5d08(ctx->f12df, ctx, src1, n1, src2, n2);
    if (ctx->f12df == 1) {
        func_020b6154(a, ctx, n, 0);
    }
    func_020d72f8(data_02121b90);
    func_020d8410(en);
    return n1 + n2;
}

#pragma thumb reset
