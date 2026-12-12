#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210fe24[];
extern char data_0210fd98[];
extern char data_0210fe38[];

s32 func_0209f0f4(W66Conn *c, char *buf, s32 *len);
char *func_020e3a28(const char *s, const char *sub);
BOOL func_020a26b0(W66Conn *c);

void func_020a2760(W66Conn *c) {
    char buf[0x400];
    s32 len;
    s32 rc;
    char *p;
    s32 n;
    func_0209c578(8, 3, 0x10, data_0210fe24);
    len = 0x400;
    rc = func_0209f0f4(c, buf, &len);
    if (rc == 3 || rc == 1)
        return;
    if (rc == 0) {
        if (c->unk194 != 0) {
            if (func_0209ebc0(&c->recv, buf, len) == 0)
                return;
            if (func_0209efec(c) == 0) {
                c->failed = 1;
                c->err = 0x11;
                return;
            }
        } else {
            if (func_0209ebc0(&c->hdr, buf, len) == 0)
                return;
        }
    }
    p = func_020e3a28(c->hdr.data, data_0210fd98);
    if (p != 0) {
        *p = 0;
        n = p - c->hdr.data;
        if (func_020a26b0(c) == 0)
            return;
        c->hdrLen = n + 2;
        if (c->status == 100 && c->unk17c != 0) {
            c->unk17c = 0;
            func_0209ee4c(&c->hdr);
            c->state = 6;
            func_0209ef70(c, 0, 0);
            func_0209c578(8, 0, 0x10, data_0210fe38);
            return;
        }
        c->state = 9;
        func_0209ef70(c, 0, 0);
        return;
    }
    if (rc == 2) {
        c->failed = 1;
        c->err = 7;
        c->sockErr = func_0209be4c(c->sock);
    }
}

#pragma thumb reset
