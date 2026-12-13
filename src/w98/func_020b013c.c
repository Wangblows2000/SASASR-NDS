#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} Addr_020b013c;

typedef void (*Cb_020b013c)(s32 a, s32 b, void *res, s32 c);

typedef struct {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    s32 f8;             /* 0x08 */
    u8 padC[4];
    s32 state;          /* 0x10 */
    u8 pad14[0x24 - 0x14];
    s32 retries;        /* 0x24 */
    s32 maxRetries;     /* 0x28 */
    u32 sendTime;       /* 0x2c */
    u32 peerIp;         /* 0x30 */
    u16 peerPort;       /* 0x34 */
    u8 pad36[0x3c - 0x36];
    Cb_020b013c cb;     /* 0x3c */
    s32 cbArg3;         /* 0x40 */
    s32 cbArg0;         /* 0x44 */
    s32 cbArg1;         /* 0x48 */
    u8 result[4];       /* 0x4c */
} Neg_020b013c;

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;            /* 0x1c */
} Glob_020b013c;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

extern Glob_020b013c data_0212170c;
extern s32 data_02111848[];
extern char data_021119a8[];
extern u8 data_02121810[];
extern char data_021119c8[];
extern char data_021119e0[];
extern char data_021119f4[];
extern char data_02111a00[];

s32 func_020afef0(s32 h);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_020af978(Neg_020b013c *n);
BOOL func_0209bfb0(s32 sock);
s32 func_0209bda4(s32 sock, void *buf, s32 len, s32 flags, Addr_020b013c *from, s32 *fromlen);
s32 func_0209be4c(s32 sock);
void func_020b0688(u8 *buf, s32 len, Addr_020b013c *from);
u32 func_0209c198(void);
void func_020afb80(Neg_020b013c *n, s32 err, s32 sock, Addr_020b013c *addr);
void func_020afbdc(Neg_020b013c *n);
void func_020afe04(Neg_020b013c *n);
void func_020afa80(Neg_020b013c *n);
void func_020b0118(s32 a);

void func_020b013c(Neg_020b013c *n) {
    Addr_020b013c from;
    s32 fromlen;
    Addr_020b013c addr;
    s32 len;

    fromlen = 8;
    if (data_0212170c.f1c != 0) {
        data_0212170c.f1c = func_020afef0(data_02111848[2]);
        data_0212170c.f1c = func_020afef0(data_02111848[1]);
    }
    if (n == NULL)
        return;
    if (n->state == 4) {
        func_0209c578(7, 2, 8, data_021119a8);
        func_020af978(n);
        return;
    }
    if (n->sock != -1 && func_0209bfb0(n->sock)) do {
        len = func_0209bda4(n->sock, data_02121810, 0x200, 0, &from, &fromlen);
        if (len == -1) {
            func_0209c578(7, 0, 8, data_021119c8, func_0209be4c(n->sock));
            break;
        }
        func_020b0688(data_02121810, len, &from);
    } while (n->state != 4 && n->sock != -1 && func_0209bfb0(n->sock));
    if ((n->state == 0 || n->state == 2) && func_0209c198() > n->sendTime) {
        if (n->retries > n->maxRetries) {
            func_0209c578(7, 0, 8, data_021119e0);
            if (n->state == 0)
                func_020afb80(n, 2, -1, 0);
            else
                func_020afb80(n, 3, -1, 0);
        } else {
            n->retries++;
            if (n->state == 0)
                func_020afbdc(n);
            else
                func_020afe04(n);
            func_0209c578(7, 0, 8, data_021119f4);
        }
    }
    if (n->state == 3 && func_0209c198() > n->sendTime) {
        addr.family = 2;
        addr.port = SWAP16(n->peerPort);
        addr.addr = n->peerIp;
        if (n->gameSock == -1)
            func_020afb80(n, 0, n->sock, &addr);
        else
            func_020afb80(n, 0, n->gameSock, &addr);
    }
    if (n->state == 1 && func_0209c198() > n->sendTime)
        func_020afb80(n, 1, -1, 0);
    if (n->state == 5 && func_0209c198() > n->sendTime) {
        if (n->retries > n->maxRetries) {
            func_0209c578(7, 0, 8, data_02111a00);
            n->cb(n->cbArg0, n->cbArg1, n->result, n->cbArg3);
            if (n->gameSock == -1)
                n->sock = -1;
            func_020b0118(n->f8);
            return;
        }
        func_020afa80(n);
        n->retries++;
        n->sendTime = func_0209c198() + 1000;
        func_0209c578(7, 0, 8, data_021119f4);
    }
}

#pragma thumb reset
