#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

typedef struct {
    u16 f0;
    u16 err;
    u8 pad4[4];
    u16 ch;
    u16 busy;
} UnkArg_0208b408;

extern char data_0210e87c[];
extern u16 func_0208b398(u16 ch);

void func_0208b408(UnkArg_0208b408 *arg) {
    u16 r;
    if (arg->err != 0) {
        func_0208ad94(arg->err);
        func_0208ad44(9);
        return;
    }
    if (data_02120380.cb != 0) {
        data_02120380.cb(0x8000000, data_0210e87c, arg->ch, arg->busy);
    }
    {
        u16 ch = arg->ch;
        u16 busy = arg->busy;
        if (data_02120380.ctx->f5e > busy) {
            data_02120380.ctx->f5e = busy;
            data_02120380.ctx->f60 = 1 << (ch - 1);
        } else if (data_02120380.ctx->f5e == busy) {
            data_02120380.ctx->f60 |= (u16)(1 << (ch - 1));
        }
        r = func_0208b398(ch + 1);
        if (r == 0x18) {
            func_0208ad44(7);
        } else if (r != 2) {
            func_0208ad44(9);
        }
    }
}

#pragma thumb reset
