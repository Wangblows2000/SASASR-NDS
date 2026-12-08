#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u8 pad4[0x7c - 4];
    u8 *buf;
    s32 len;
    u8 pad84[0x6b4 - 0x84];
    void *conn;
    u8 pad6b8[0x7cc - 0x6b8];
    s32 f7cc;
} UnkStruct_020b4b7c;

BOOL func_0209bfb0(void *c);
int func_0209bd94(void *c, u8 *buf, int n, int z);
void func_020b3944(UnkStruct_020b4b7c *o);
void func_020b2108(void *h, u8 *buf, int n);
int func_020b43d4(UnkStruct_020b4b7c *o);
int func_020b4a84(UnkStruct_020b4b7c *o);

int func_020b4b7c(UnkStruct_020b4b7c *o) {
    int len;
    int n;
    int r;
    if (!func_0209bfb0(o->conn)) {
        return 0;
    }
    len = o->len;
    n = func_0209bd94(o->conn, o->buf + len, 0x1000 - len, 0);
    r = 0;
    if (n == -1 || n == 0) {
        func_020b3944(o);
        return 3;
    }
    o->len += n;
    if (o->state == 2 || o->f7cc > 0) {
        func_020b2108((u8 *)o + 0x6c0, o->buf + len, o->len - len);
    }
    if (o->state == 3) {
        r = func_020b43d4(o);
    }
    if (r != 0) {
        return r;
    }
    if (o->state == 2 && o->len > 0) {
        return func_020b4a84(o);
    }
    return 0;
}

#pragma thumb reset
