// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void func_020d5174(void *p, int v, int n);
u8 func_020b56e4(void);
BOOL func_020b4f9c(int *need, u8 id);
void func_020b5558(void);
void func_020b5b3c(void);
BOOL func_020d7d8c(void);
void func_020d7d48(void);
BOOL func_020d7ee4(void);
void func_020d7ec0(void);
void func_020d7ef0(void *alarm);

int func_020b4e78(W39Ctx *buf, int size, u8 id) {
    int en = func_020d83fc();
    int need = 0;
    if (data_02121b7c.ctx != 0) {
        func_020d8410(en);
        return 1;
    }
    if (buf == 0) {
        func_020d8410(en);
        return 1;
    }
    if ((u32)buf & 0x1f) {
        func_020d8410(en);
        return 1;
    }
    func_020d5174(buf, 0, size);
    if (id == 0) {
        id = *(u8 *)&data_02121b7c;
        if (id == 0) {
            id = func_020b56e4();
        }
    }
    if (!func_020b4f9c(&need, id)) {
        func_020d8410(en);
        return 1;
    }
    if (size < need) {
        func_020d8410(en);
        return 6;
    }
    data_02121b7c.ctx = buf;
    data_02121b7c.ctx->state = 1;
    data_02121b7c.ctx->f12da = 0;
    data_02121b7c.ctx->f12d8 = 0;
    data_02121b7c.ctx->f12dc = 0;
    data_02121b7c.ctx->f12dd = 0;
    data_02121b7c.ctx->f12df = id;
    func_020b5558();
    func_020b5b3c();
    if (!func_020d7d8c()) {
        func_020d7d48();
    }
    if (!func_020d7ee4()) {
        func_020d7ec0();
    }
    func_020d7ef0(data_02121b7c.ctx->alarm);
    func_020d8410(en);
    return 0;
}

#pragma thumb reset
