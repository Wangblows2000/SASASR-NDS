#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} Magic_020afa80;

typedef struct {
    u8 b[4];
} B4_020afa80;

typedef struct {
    Magic_020afa80 magic; /* 0x00 */
    u8 version;         /* 0x06 */
    u8 type;            /* 0x07 */
    u32 cookie;         /* 0x08 */
    u8 porttype;        /* 0x0c */
    u8 clientindex;     /* 0x0d */
    u8 usegameport;     /* 0x0e */
    B4_020afa80 f0f;    /* 0x0f */
    B4_020afa80 f13;    /* 0x13 */
    char gamename[0x35];/* 0x17 */
} Pkt_020afa80;

typedef struct {
    s32 sock;           /* 0x00 */
    s32 gameSock;       /* 0x04 */
    u32 cookie;         /* 0x08 */
    s32 clientIndex;    /* 0x0c */
    u8 pad10[0x44 - 0x10];
    s32 f44;            /* 0x44 */
} Neg_020afa80;

typedef struct {
    u8 pad0[0x28];
    u32 ip0;            /* 0x28 */
} Servers_020afa80;

#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

extern Magic_020afa80 NNMagicData;
extern B4_020afa80 sData_natneg;
extern B4_020afa80 natMappingScheme;
extern char __GSIACGamename[];
extern u32 matchup1ip;
extern char data_0211185c[];
extern Servers_020afa80 sStatics_natneg;

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void SendPacket(s32 sock, u32 ip, u16 port, void *p, s32 len);
u32 strlen(const char *s);
void memcpy(void *dst, const void *src, u32 n);
char *SOC_InetNtoA(u32 ip);

void SendReportPacket(Neg_020afa80 *n) {
    Pkt_020afa80 p;
    { u8 *d = (u8 *)&p; const u8 *q = (const u8 *)&NNMagicData; d[0] = q[0]; d[1] = q[1]; d[2] = q[2]; d[3] = q[3]; d[4] = q[4]; d[5] = q[5]; }
    p.version = 3;
    p.type = 0xd;
    p.cookie = SWAP32(n->cookie);
    p.clientindex = n->clientIndex;
    p.usegameport = (n->f44 == 0) ? 1 : 0;
    { u8 *d = (u8 *)&p.f0f; const u8 *q = (const u8 *)&sData_natneg; d[0] = q[0]; d[1] = q[1]; d[2] = q[2]; d[3] = q[3]; }
    { u8 *d = (u8 *)&p.f13; const u8 *q = (const u8 *)&natMappingScheme; d[0] = q[0]; d[1] = q[1]; d[2] = q[2]; d[3] = q[3]; }
    if (strlen(__GSIACGamename) != 0) {
        memcpy(p.gamename, __GSIACGamename, 0x32);
    }
    gsDebugFormat(7, 0, 8, data_0211185c, SOC_InetNtoA(matchup1ip), 0x6cfd, p.usegameport);
    SendPacket(n->sock, sStatics_natneg.ip0, 0x6cfd, &p, 0x49);
}

#pragma thumb reset
