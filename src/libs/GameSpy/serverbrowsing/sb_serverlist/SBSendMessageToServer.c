#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u8 pad4[0x6b4 - 4];
    void *conn;
} UnkStruct_020b4c28;

typedef struct {
    u8 b[4];
} UnkStruct_020b4c28_addr;

typedef struct {
    u8 b[2];
} UnkStruct_020b4c28_port;

int send(void *c, const void *a, int b, int d);
int SBServerListConnectAndQuery(UnkStruct_020b4c28 *o, int a, int b, int c, int d);
int SendWithRetry(UnkStruct_020b4c28 *o, void *a, int b);

static inline void Cp2(void *d, const void *s) {
    u8 *dd = (u8 *)d;
    const u8 *ss = (const u8 *)s;
    dd[0] = ss[0];
    dd[1] = ss[1];
}

static inline void Cp4(void *d, const void *s) {
    u8 *dd = (u8 *)d;
    const u8 *ss = (const u8 *)s;
    dd[0] = ss[0];
    dd[1] = ss[1];
    dd[2] = ss[2];
    dd[3] = ss[3];
}

static inline u16 Swap16(u16 v) {
    return (u16)(((v >> 8) & 0xff) | ((v << 8) & 0xff00));
}

static inline void Put16(u8 *d, u16 v) {
    Cp2(d, &v);
}

int SBSendMessageToServer(UnkStruct_020b4c28 *o, UnkStruct_020b4c28_addr addr, UnkStruct_020b4c28_port port, const void *buf, s32 len) {
    u8 pkt[16];
    int r;
    if (o->state == 1) {
        SBServerListConnectAndQuery(o, 0, 0, 2, 0);
    }
    if (o->state == 1) {
        return 3;
    }
    Put16(pkt, Swap16(len + 9));
    pkt[2] = 2;
    Cp4(pkt + 3, &addr);
    Cp2(pkt + 7, &port);
    r = SendWithRetry(o, pkt, 9);
    if (r != 0) {
        return r;
    }
    if (send(o->conn, buf, len, 0) < 0) {
        return 3;
    }
    return 0;
}

#pragma thumb reset
