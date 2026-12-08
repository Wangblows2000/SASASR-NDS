#include <nitro/types.h>
#include "w30/wctx.h"

#pragma thumb on

extern void func_020d8564(void *mac);
extern s32 func_0208b398(u16 ch);

BOOL func_0208b308(void) {
    u16 mac[3];
    s32 r;
    u32 v;
    func_020d8564(mac);
    v = *(volatile u32 *)0x02fffc3c;
    data_02120380.ctx->rand = mac[2] + (mac[1] + (mac[0] + v));
    data_02120380.ctx->rand = data_02120380.ctx->rand * 0x10dcd + 0x3039;
    data_02120380.ctx->f5c = 0;
    data_02120380.ctx->f5e = 0x65;
    func_0208ad44(3);
    r = func_0208b398(1);
    if (r == 0x18) {
        func_0208ad94(0x18);
        func_0208ad44(9);
        return FALSE;
    }
    if (r != 2) {
        func_0208ad94(r);
        func_0208ad44(9);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
