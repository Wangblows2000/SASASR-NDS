#include <nitro/types.h>
#include "w66/conn.h"

#pragma thumb on

extern char data_0210ff28[];

s32 func_0209f0f4(W66Conn *c, char *buf, s32 *len);
u32 func_0209c198(void);
void *func_0209c67c(u32 size);
void func_0209c69c(void *p);
BOOL func_020a2974(W66Conn *c, const char *buf, s32 len);

void func_020a2ec4(W66Conn *c) {
    s32 len;
    s32 size;
    u32 start;
    u32 elapsed;
    char *buf;
    s32 rc;
    s32 n;
    start = func_0209c198();
    elapsed = 0;
    func_0209c578(8, 3, 0x10, data_0210ff28);
    size = 0x2000;
    buf = func_0209c67c(size);
    if (buf == 0) {
        c->failed = 1;
        c->err = 1;
        return;
    }
    while (c->failed == 0 && elapsed < c->timeout) {
        len = size;
        rc = func_0209f0f4(c, buf, &len);
        if (rc == 3 || rc == 1)
            break;
        if (rc == 2) {
            c->failed = 1;
            if (c->contentLen > 0 && c->recvLen < c->contentLen)
                c->err = 0xf;
            break;
        }
        if (c->unk194 != 0) {
            if (func_0209ebc0(&c->recv, buf, len) == 0)
                break;
            c->hdr.len = c->hdr.pos;
            if (func_0209efec(c) == 0) {
                c->failed = 1;
                c->err = 0x11;
                break;
            }
            n = c->hdr.len - c->hdr.pos;
            if (n != 0) {
                if (func_020a2974(c, c->hdr.data + c->hdr.pos, n) == 0)
                    break;
            }
        } else {
            if (func_020a2974(c, buf, len) == 0)
                break;
        }
        elapsed = func_0209c198() - start;
    }
    func_0209c69c(buf);
}

#pragma thumb reset
