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

BOOL CanReceiveOnSocket(void *c);
int recv(void *c, u8 *buf, int n, int z);
void ErrorDisconnect(UnkStruct_020b4b7c *o);
void GOADecrypt(void *h, u8 *buf, int n);
int ProcessMainListData(UnkStruct_020b4b7c *o);
int ProcessAdHocData(UnkStruct_020b4b7c *o);

int ProcessIncomingData(UnkStruct_020b4b7c *o) {
    int len;
    int n;
    int r;
    if (!CanReceiveOnSocket(o->conn)) {
        return 0;
    }
    len = o->len;
    n = recv(o->conn, o->buf + len, 0x1000 - len, 0);
    r = 0;
    if (n == -1 || n == 0) {
        ErrorDisconnect(o);
        return 3;
    }
    o->len += n;
    if (o->state == 2 || o->f7cc > 0) {
        GOADecrypt((u8 *)o + 0x6c0, o->buf + len, o->len - len);
    }
    if (o->state == 3) {
        r = ProcessMainListData(o);
    }
    if (r != 0) {
        return r;
    }
    if (o->state == 2 && o->len > 0) {
        return ProcessAdHocData(o);
    }
    return 0;
}

#pragma thumb reset
