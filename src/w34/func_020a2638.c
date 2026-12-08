#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210fe08[];

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
s32 func_0209be58(s32 sock, s32 *rd, s32 *wr, s32 *ex);
s32 func_0209be4c(s32 sock);
void func_0209ef70(W34GConn *c, s32 a, s32 b);

void func_020a2638(W34GConn *c) {
    s32 rd;
    s32 ex;
    s32 rc;
    func_0209c578(8, 3, 0x10, data_0210fe08);
    rc = func_0209be58(c->sock, &rd, 0, &ex);
    if (rc == -1 || (rc == 1 && ex != 0)) {
        c->failed = 1;
        c->err = 5;
        if (rc == -1) {
            c->sockErr = func_0209be4c(c->sock);
        } else {
            c->sockErr = 0;
        }
        return;
    }
    if (rc == 1 && rd != 0) {
        c->state = 8;
        func_0209ef70(c, 0, 0);
    }
}

#pragma thumb reset
