#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210fd3c[];

s32 func_0209f0f4(W66Conn *c, char *buf, s32 *len);

void func_020a22b8(W66Conn *c) {
    char buf[0x401];
    s32 len;
    s32 rc;
    if (c->unk198 == 0) {
        func_0209c578(8, 3, 0x10, data_0210fd3c);
        if (c->cb1a0(c, c->unk190) == 3) {
            c->failed = 1;
            c->err = 0x11;
            return;
        }
    }
    if (c->send.pos < c->send.len) {
        if (func_0209ee60(c) == 0)
            return;
        if (c->send.pos < c->send.len)
            return;
        func_0209ee4c(&c->send);
    }
    len = 0x401;
    rc = func_0209f0f4(c, buf, &len);
    if (rc == 2 || rc == 3) {
        c->failed = 1;
        c->err = 0x11;
        return;
    }
    if (rc != 0)
        return;
    if (func_0209ebc0(&c->recv, buf, len) == 0)
        return;
    if (func_0209efec(c) == 0) {
        c->failed = 1;
        c->err = 0x11;
        return;
    }
    if (c->unk19c != 0) {
        c->state = 5;
        func_0209ef70(c, 0, 0);
    }
}

#pragma thumb reset
