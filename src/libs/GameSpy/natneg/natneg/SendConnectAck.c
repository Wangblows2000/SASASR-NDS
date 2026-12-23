#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} Magic_020b0384;

typedef struct {
    Magic_020b0384 magic; /* 0x00 */
    u8 version;         /* 0x06 */
    u8 type;            /* 0x07 */
    u32 cookie;         /* 0x08 */
    u8 porttype;        /* 0x0c */
    u8 clientindex;     /* 0x0d */
    u8 pad0e[0x4c - 0xe];
} Pkt_020b0384;

typedef struct {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    u32 cookie;         /* 0x08 */
    s32 clientIndex;    /* 0x0c */
} Neg_020b0384;

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SockAddr_020b0384;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

extern Magic_020b0384 NNMagicData;
extern char data_02111a18[];

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void SendPacket(s32 sock, u32 ip, u16 port, void *p, s32 len);

void SendConnectAck(Neg_020b0384 *n, SockAddr_020b0384 *from) {
    Pkt_020b0384 p;
    { u8 *d = (u8 *)&p; const u8 *q = (const u8 *)&NNMagicData; d[0] = q[0]; d[1] = q[1]; d[2] = q[2]; d[3] = q[3]; d[4] = q[4]; d[5] = q[5]; }
    p.version = 3;
    p.type = 6;
    p.cookie = SWAP32(n->cookie);
    p.clientindex = n->clientIndex;
    gsDebugFormat(7, 0, 8, data_02111a18);
    SendPacket(n->sock, from->addr, SWAP16(from->port), &p, 0x15);
}

#pragma thumb reset
