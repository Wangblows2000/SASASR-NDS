#ifndef W66_CONN_H
#define W66_CONN_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W66Buf {
    void *conn;         /* 0x00 */
    char *data;         /* 0x04 */
    s32 cap;            /* 0x08 */
    s32 len;            /* 0x0c */
    s32 pos;            /* 0x10 */
    s32 growBy;         /* 0x14 */
    s32 fixed;          /* 0x18 */
    s32 unk1C;          /* 0x1c */
    s32 readOnly;       /* 0x20 */
} W66Buf;

struct W66Conn;
typedef s32 (*W66ConnCb)(struct W66Conn *c, void *arg);

/* HTTP connection object (same object as w34 W34HConn/W34GConn) */
typedef struct W66Conn {
    u8 pad0[0x10];
    s32 state;              /* 0x10 */
    char *url;              /* 0x14 */
    char *host;             /* 0x18 */
    u32 ip;                 /* 0x1c */
    u16 port;               /* 0x20 */
    u8 pad22[2];
    char *path;             /* 0x24 */
    s32 secure;             /* 0x28 */
    u8 pad2c[0x3c - 0x2c];
    s32 err;                /* 0x3c */
    u8 pad40[0x4c - 0x40];
    s32 sock;               /* 0x4c */
    s32 sockErr;            /* 0x50 */
    W66Buf send;            /* 0x54 */
    u8 pad78[0x9c - 0x78];
    W66Buf hdr;             /* 0x9c */
    W66Buf recv;            /* 0xc0 */
    u8 padE4[0x114 - 0xe4];
    s32 status;             /* 0x114 */
    u8 pad118[4];
    s32 hdrLen;             /* 0x11c */
    s32 failed;             /* 0x120 */
    s32 recvLen;            /* 0x124 */
    s32 contentLen;         /* 0x128 */
    u8 pad12c[0x158 - 0x12c];
    s32 unk158;             /* 0x158 */
    u8 pad15c[0x17c - 0x15c];
    s32 unk17c;             /* 0x17c */
    u8 pad180[0x184 - 0x180];
    u32 timeout;            /* 0x184 */
    char *proxy;            /* 0x188 */
    u16 proxyPort;          /* 0x18c */
    u8 pad18e[0x190 - 0x18e];
    u8 unk190[4];           /* 0x190 */
    s32 unk194;             /* 0x194 */
    s32 unk198;             /* 0x198 */
    s32 unk19c;             /* 0x19c */
    W66ConnCb cb1a0;        /* 0x1a0 */
} W66Conn;

typedef struct W66SockAddrIn {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} W66SockAddrIn;

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void ghiCallProgressCallback(W66Conn *c, s32 a, s32 b);
s32 socket(s32 domain, s32 type, s32 proto);
s32 GOAGetLastError(s32 sock);
s32 SetSockBlocking(s32 s, s32 v);
BOOL SetReceiveBufferSize(s32 s, s32 val);
s32 connect(s32 s, const W66SockAddrIn *addr, s32 len);
s32 GSISocketSelect(s32 sock, s32 *rd, s32 *wr, s32 *ex);
BOOL ghiAppendDataToBuffer(W66Buf *b, const char *s, s32 n);
void ghiResetBuffer(W66Buf *b);
BOOL ghiSendBufferedData(W66Conn *c);
BOOL ghiDecryptReceivedData(W66Conn *c);

#ifdef __cplusplus
}
#endif
#endif
