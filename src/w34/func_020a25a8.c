#include <nitro/types.h>
#include "w34/hconn.h"

#pragma thumb on

extern char data_0210fdfc[];

s32 func_020a1d24(W34HConn *c);
void func_020a13b8(W34HConn *c);
s32 func_0209be58(s32 sock, s32 *rd, s32 *wr, s32 *ex);
void func_0209efa0(W34HConn *c);

void func_020a25a8(W34HConn *c) {
    s32 old;
    s32 rc;
    s32 rd;
    func_0209c578(8, 3, 0x10, data_0210fdfc);
    old = c->sent;
    rc = func_020a1d24(c);
    if (rc == 0) {
        rd = 0;
        func_020a13b8(c);
        if (func_0209be58(c->sock, &rd, 0, 0) == 1 && rd != 0) {
            c->state = 8;
            func_0209ef70(c, 0, 0);
        }
        return;
    }
    if (rc == 3) {
        c->unk17C = 0;
        return;
    }
    if (old != c->sent) {
        func_0209efa0(c);
    }
    if (rc == 1) {
        func_020a13b8(c);
        c->unk180 = 1;
        c->state = 7;
        func_0209ef70(c, 0, 0);
    }
}

#pragma thumb reset
