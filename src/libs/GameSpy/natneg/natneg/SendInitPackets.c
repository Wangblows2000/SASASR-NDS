#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 magic[6];        /* 0x00 */
    u8 version;         /* 0x06 */
    u8 type;            /* 0x07 */
    u32 cookie;         /* 0x08 */
    u8 porttype;        /* 0x0c */
    u8 clientindex;     /* 0x0d */
    u8 usegameport;     /* 0x0e */
    u8 localip[4];      /* 0x0f */
    u8 localport[2];    /* 0x13 */
    char gamename[0x43];/* 0x15 */
} Pkt_020afbdc;

typedef struct {
    u8 b[6];
} Magic_020afbdc;

typedef struct {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    u32 cookie;         /* 0x08 */
    s32 clientIndex;    /* 0x0c */
    u8 pad10[4];
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    s32 f1c;            /* 0x1c */
    s32 f20;            /* 0x20 */
    s32 f24;            /* 0x24 */
    s32 retries;        /* 0x28 */
    u32 sendTime;       /* 0x2c */
} Neg_020afbdc;

typedef struct {
    u8 pad0[0x20];
    u32 ip2;    /* 0x20 */
    u32 ip1;    /* 0x24 */
    u32 ip0;    /* 0x28 */
} Servers_020afbdc;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

extern Magic_020afbdc NNMagicData;
extern char __GSIACGamename[];
extern u32 matchup1ip;
extern u32 matchup2ip;
extern u32 matchup3ip;
extern Servers_020afbdc sStatics_natneg;
extern char data_02111884[];
extern char data_021118a4[];
extern char data_021118c4[];
extern char data_021118e4[];

u32 GetLocalIP_natneg(void);
s32 GetLocalPort_natneg(s32 sock);
char *strcpy(char *d, const char *s);
u32 strlen(const char *s);
char *SOC_InetNtoA(u32 ip);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void SendPacket(s32 sock, u32 ip, u16 port, Pkt_020afbdc *p, s32 len);
u32 current_time(void);

static inline void PutU32_020afbdc(u8 *d, u32 v) {
    d[0] = v >> 24;
    d[1] = v >> 16;
    d[2] = v >> 8;
    d[3] = v;
}

static inline void PutU16_020afbdc(u8 *d, u16 v) {
    d[0] = v >> 8;
    d[1] = v;
}

void SendInitPackets(Neg_020afbdc *n) {
    u8 raw[0x58];
    Pkt_020afbdc *p = (Pkt_020afbdc *)raw;
    s32 len;

    p->type = 0;
    { u8 *d = (u8 *)p; const u8 *q = (const u8 *)&NNMagicData; d[0] = q[0]; d[1] = q[1]; d[2] = q[2]; d[3] = q[3]; d[4] = q[4]; d[5] = q[5]; }
    p->version = 3;
    p->cookie = SWAP32(n->cookie);
    p->clientindex = n->clientIndex;
    p->usegameport = (n->gameSock == -1) ? 0 : 1;
    PutU32_020afbdc(raw+0xf, SWAP32(GetLocalIP_natneg()));
    PutU16_020afbdc(raw+0x13, 0);
    strcpy((char*)&raw[0x15], __GSIACGamename);
    len = strlen(__GSIACGamename) + 0x16;
    if (p->usegameport && n->f14 == 0) {
        p->porttype = 0;
        gsDebugFormat(7, 0, 8, data_02111884, SOC_InetNtoA(matchup1ip), 0x6cfd);
        SendPacket(n->gameSock, sStatics_natneg.ip0, 0x6cfd, p, len);
    }
    if (n->f18 == 0) {
        p->porttype = 1;
        gsDebugFormat(7, 0, 8, data_021118a4, SOC_InetNtoA(matchup1ip), 0x6cfd);
        SendPacket(n->sock, sStatics_natneg.ip0, 0x6cfd, p, len);
    }
    PutU16_020afbdc(raw+0x13, SWAP16(GetLocalPort_natneg(p->usegameport ? n->gameSock : n->sock)));
    if (n->f1c == 0) {
        p->porttype = 2;
        gsDebugFormat(7, 0, 8, data_021118c4, SOC_InetNtoA(matchup2ip), 0x6cfd);
        SendPacket(n->sock, sStatics_natneg.ip1, 0x6cfd, p, len);
    }
    if (n->f20 == 0) {
        p->porttype = 3;
        gsDebugFormat(7, 0, 8, data_021118e4, SOC_InetNtoA(matchup3ip), 0x6cfd);
        SendPacket(n->sock, sStatics_natneg.ip2, 0x6cfd, p, len);
    }
    n->sendTime = current_time() + 500;
    n->retries = 10;
}

#pragma thumb reset
