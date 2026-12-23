#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

BOOL func_0209ec58(W34GBuf *b, const char *s, s32 n);
BOOL func_0209ee60(W34GConn *c);
void func_0209ee4c(W34GBuf *b);
s32 func_0209f1c0(W34GConn *c, const char *data, s32 len);

s32 func_0209f230(W34GConn *c, const char *data, s32 len) {
    s32 n = 0;
    if (c->unk194 != 0 && c->unk19C == 1) {
        if (!func_0209ec58(&c->send, data, len)) {
            return 0;
        }
        if (!func_0209ee60(c)) {
            return 0;
        }
        if (c->send.pos >= c->send.len) {
            func_0209ee4c(&c->send);
            return 1;
        }
        return 2;
    }
    if (c->send.pos >= c->send.len) {
        n = func_0209f1c0(c, data, len);
        if (n == -1) {
            return 0;
        }
        if (n == len) {
            return 1;
        }
    }
    if (!func_0209ebc0(&c->send, data + n, len - n)) {
        return 0;
    }
    return 2;
}

#pragma thumb reset
