#include <nitro/types.h>
#include "libs/GameSpy/natneg/natneg.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/natneg/NATify.h"
#include "libs/GameSpy/types.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct Glob_020b013c Glob_020b013c;
typedef struct Magic_020afa80 Magic_020afa80;
typedef struct Magic_020b0384 Magic_020b0384;
typedef struct Pkt_020afa80 Pkt_020afa80;
typedef struct Pkt_020afbdc Pkt_020afbdc;
typedef struct Pkt_020b0384 Pkt_020b0384;
typedef struct UnkAddr_020b004c UnkAddr_020b004c;
typedef struct UnkB14_020b0688 UnkB14_020b0688;
typedef struct UnkB15_020b0688 UnkB15_020b0688;
typedef struct UnkMagic_020afe04 UnkMagic_020afe04;
typedef struct UnkPkt_020afe04 UnkPkt_020afe04;
typedef struct UnkPkt_020b0688 UnkPkt_020b0688;
typedef struct UnkStruct_020af978_g UnkStruct_020af978_g;
typedef struct UnkStruct_020afef0_g UnkStruct_020afef0_g;
typedef struct UnkStruct_0212170c UnkStruct_0212170c;

struct UnkAddr_020b004c {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct UnkB14_020b0688 { u8 b[0x14]; };

struct UnkB15_020b0688 { u8 b[0x15]; };

struct UnkPkt_020b0688 { u8 magic[6]; u8 ver; u8 type; u32 id; u8 rest[0x40]; };

typedef void (*CbFn_020afef0)(s32, NAT);

struct UnkStruct_020afef0_g {
    u8 pad0[8];
    s32 unk8;
    CbFn_020afef0 cb;   /* 0x0c */
    u32 lastTime;       /* 0x10 */
};

struct Glob_020b013c {
    u8 pad0[0x1c];
    s32 f1c;            /* 0x1c */
};

struct UnkStruct_020af978_g { s32 list; };

struct UnkStruct_0212170c {
    u32 f0;
    u32 f4;
    u32 pad8[3];
    u32 f14;
    u32 f18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
};

struct Magic_020b0384 {
    u8 b[6];
};

struct Pkt_020b0384 {
    Magic_020b0384 magic; /* 0x00 */
    u8 version;         /* 0x06 */
    u8 type;            /* 0x07 */
    u32 cookie;         /* 0x08 */
    u8 porttype;        /* 0x0c */
    u8 clientindex;     /* 0x0d */
    u8 pad0e[0x4c - 0xe];
};

struct Pkt_020afbdc {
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
};

struct UnkMagic_020afe04 {
    u8 b[6];
};

struct UnkPkt_020afe04 {
    UnkMagic_020afe04 magic;
    u8 ver;
    u8 type;
    u32 id;
    u32 addr;
    u16 port;
    u8 f12;
    u8 f13;
    u8 rest[0x38];
};

struct Magic_020afa80 {
    u8 b[6];
};

struct Pkt_020afa80 {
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
};

#pragma thumb on

void RemoveNegotiator(void *p) {
    s32 i;
    for (i = 0; i < ArrayLength((u8 *)(*(UnkStruct_020af978_g *)&sStatics_natneg).list); i++) {
        if (p == ArrayNth((DArrayImplementation *)(*(UnkStruct_020af978_g *)&sStatics_natneg).list, i)) {
            ArrayRemoveAt((u8 *)(*(UnkStruct_020af978_g *)&sStatics_natneg).list, i);
            return;
        }
    }
}

void NNFreeNegotiateList(void) {
    s32 t0 = *(u32 *)((u8 *)&sStatics_natneg);
    if (t0 != 0) {
        ArrayFree((DArrayImplementation *)t0);
        *(u32 *)((u8 *)&sStatics_natneg) = 0;
    }
}

s32 CheckMagic(s32 p0) {
    s32 t0 = memcmp((const void *)p0, ((u8 *)&NNMagicData), 6);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

s32 SendPacket(s32 sock, u32 addr, s32 port, const void *data, s32 len) {
    SOCSockAddrIn sa;
    sa.family = 2;
    sa.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    sa.addr = addr;
    return sendto(sock, data, len, 0, &sa, 8);
}

u32 GetLocalIP_natneg(void) {
    s32 i;
    HOSTENT *h;
    u32 addr = 0;
    s32 *e;
    h = getlocalhost();
    if (h == NULL) return addr;
    for (i = 0;; i++) {
        e = (s32 *)h->addrList[i];
        if (e == NULL) break;
        if (*e != 0x0100007f) {
            addr = *e;
            if (IsPrivateIP(e)) return addr;
        }
    }
    return addr;
}

u16 GetLocalPort_natneg(s32 sock) {
    SOCSockAddrIn sa;
    s32 len = 8;
    if (((s32 (*)(s32, SOCSockAddrIn *, s32 *))getsockname)(sock, &sa, &len) == -1) return 0;
    return sa.port;
}

#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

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
    gsDebugFormat(7, 0, 8, data_0211185c, ((char * (*)(u32))SOC_InetNtoA)(matchup1ip), 0x6cfd, p.usegameport);
    SendPacket(n->sock, sStatics_natneg.ip0, 0x6cfd, &p, 0x49);
}

void StartReport(_NATNegotiator *o, s32 res, s32 res2, UnkStruct_020afb80_k *key) {
    o->result = res;
    o->resultSocket = res2;
    if (key != NULL) {
        (*(UnkStruct_020afb80_k *)&o->resultRemoteAddr) = *key;
    }
    if ((u32)(res - 1) <= 1) {
        o->state = 3;
        o->completedCallback(o->result, o->resultSocket, (SOCKADDR_IN *)&(*(UnkStruct_020afb80_k *)&o->resultRemoteAddr), o->userdata);
        ((void (*)(s32))NNCancel)(o->cookie);
    } else {
        SendReportPacket((Neg_020afa80 *)o);
        o->state = 5;
        o->retryTime = ((s32 (*)(void))current_time)() + 1000;
        o->retryCount = 0;
        o->maxRetryCount = 5;
    }
}

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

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
        gsDebugFormat(7, 0, 8, data_02111884, ((char * (*)(u32))SOC_InetNtoA)(matchup1ip), 0x6cfd);
        SendPacket(n->gameSock, sStatics_natneg.ip0, 0x6cfd, p, len);
    }
    if (n->f18 == 0) {
        p->porttype = 1;
        gsDebugFormat(7, 0, 8, data_021118a4, ((char * (*)(u32))SOC_InetNtoA)(matchup1ip), 0x6cfd);
        SendPacket(n->sock, sStatics_natneg.ip0, 0x6cfd, p, len);
    }
    PutU16_020afbdc(raw+0x13, SWAP16(GetLocalPort_natneg(p->usegameport ? n->gameSock : n->sock)));
    if (n->f1c == 0) {
        p->porttype = 2;
        gsDebugFormat(7, 0, 8, data_021118c4, ((char * (*)(u32))SOC_InetNtoA)(matchup2ip), 0x6cfd);
        SendPacket(n->sock, sStatics_natneg.ip1, 0x6cfd, p, len);
    }
    if (n->f20 == 0) {
        p->porttype = 3;
        gsDebugFormat(7, 0, 8, data_021118e4, ((char * (*)(u32))SOC_InetNtoA)(matchup3ip), 0x6cfd);
        SendPacket(n->sock, sStatics_natneg.ip2, 0x6cfd, p, len);
    }
    n->sendTime = current_time() + 500;
    n->retries = 10;
}

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void SendPingPacket(UnkStruct_020afe04 *c) {
    UnkPkt_020afe04 p;
    s32 sock;

    { u8 *d = (u8 *)&p; const u8 *s = (const u8 *)&NNMagicData; d[0]=s[0]; d[1]=s[1]; d[2]=s[2]; d[3]=s[3]; d[4]=s[4]; d[5]=s[5]; }
    p.ver = 3;
    p.type = 7;
    p.id = HTONL(c->f8);
    p.addr = c->ip.addr;
    p.port = (u16)(((c->port >> 8) & 0xff) | ((c->port << 8) & 0xff00));
    p.f12 = c->f36;
    p.f13 = (c->state == 2) ? 0 : 1;
    gsDebugFormat(7, 0, 8, data_02111904, ((char * (*)(UnkInAddr_020afe04))SOC_InetNtoA)(c->ip), c->port, c->f36);
    sock = c->sock1;
    if (sock == -1) {
        sock = c->sock0;
    }
    SendPacket(sock, c->ip.addr, c->port, &p, 0x14);
    c->f2c = current_time() + 700;
    c->f28 = 12;
    if (c->f36) {
        c->f37 = 1;
    }
}

BOOL NatDetectionThink(s32 h) {
    BOOL r = TRUE;
    if (h != -1) {
        if (((u32 (*)(void))current_time)() - (*(UnkStruct_020afef0_g *)&sStatics_natneg).lastTime < 10000) {
            r = ((BOOL (*)(s32, NAT *))NatifyThink)(h, &sNat_natneg);
        } else {
            r = FALSE;
        }
        if (!r) {
            (*(UnkStruct_020afef0_g *)&sStatics_natneg).cb(DetermineNatType(&sNat_natneg), sNat_natneg);
            sData_natneg.natType = data_021217b8.unkc;
            (*(UnkStruct_020afef0_g *)&sStatics_natneg).unk8 = data_021217b8.unk10;
            if (sData_natneg.natDetectSock2 != -1) ((void (*)(s32))closesocket)(sData_natneg.natDetectSock2);
            sData_natneg.natDetectSock2 = -1;
            if (sData_natneg.natDetectSock1 != -1) ((void (*)(s32))closesocket)(sData_natneg.natDetectSock1);
            sData_natneg.natDetectSock1 = -1;
        }
    }
    return r;
}

s32 NameToIp(s32 p0) {
    s32 t0 = ((s32 (*)())inet_addr)();
    s32 v1 = t0;
    if (t0 == -1) {
        s32 t2 = ((s32 (*)())SOC_GetHostByName)(p0, -1);
        if (t2 == 0) {
            return 0;
        }
        v1 = *(u32 *)*(u32 *)*(u32 *)((u8 *)t2 + 0xc);
    }
    return v1;
}

s32 ResolveServer(const char *name, s32 arg) {
    char buf[0x40];
    if (name == NULL) {
        name = buf;
        OS_SNPrintf(buf, 0x40, data_02111934, __GSIACGamename, arg);
    }
    return NameToIp((s32)name);
}

BOOL ResolveServers(void) {
    if ((*(UnkStruct_0212170c *)&sStatics_natneg).f28 == 0) {
        (*(UnkStruct_0212170c *)&sStatics_natneg).f28 = ResolveServer((const char *)(*(UnkStruct_0212170c *)&sStatics_natneg).f4, (s32)data_0211193c);
    }
    if ((*(UnkStruct_0212170c *)&sStatics_natneg).f24 == 0) {
        (*(UnkStruct_0212170c *)&sStatics_natneg).f24 = ResolveServer((const char *)(*(UnkStruct_0212170c *)&sStatics_natneg).f18, (s32)data_02111958);
    }
    if ((*(UnkStruct_0212170c *)&sStatics_natneg).f20 == 0) {
        (*(UnkStruct_0212170c *)&sStatics_natneg).f20 = ResolveServer((const char *)(*(UnkStruct_0212170c *)&sStatics_natneg).f14, (s32)data_02111974);
    }
    if ((*(UnkStruct_0212170c *)&sStatics_natneg).f28 == 0 || (*(UnkStruct_0212170c *)&sStatics_natneg).f24 == 0 || (*(UnkStruct_0212170c *)&sStatics_natneg).f20 == 0) {
        return FALSE;
    }
    return TRUE;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

s32 NNBeginNegotiationWithSocket(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    UnkAddr_020b004c sa;
    s32 len;
    _NATNegotiator *c;

    if (__GSIACResult != 1) {
        return 2;
    }
    if (!ResolveServers()) {
        return 3;
    }
    c = AddNegotiator();
    if (c == NULL) {
        return 1;
    }
    c->gameSock = a0;
    c->clientindex = a2;
    c->cookie = a1;
    c->progressCallback = (NegotiateProgressFunc)a3;
    c->completedCallback = (NegotiateCompletedFunc)a4;
    c->userdata = (void *)a5;
    c->negotiateSock = ((s32 (*)(s32, s32, s32))socket)(2, 2, 0);
    c->retryCount = 0;
    c->gotRemoteData = 0;
    c->sendGotRemoteData = 0;
    c->guessedIP = 0;
    c->guessedPort = 0;
    c->maxRetryCount = 0;
    c->result = 5;
    if (c->negotiateSock == -1) {
        RemoveNegotiator(c);
        return 2;
    }
    SendInitPackets((Neg_020afbdc *)c);
    len = 8;
    getsockname(c->negotiateSock, (u8 *)&sa, (u8 *)&len);
    gsDebugFormat(7, 0, 8, data_02111990, NTOHS(sa.port));
    return 0;
}

void NNCancel(void) {
    s32 t0 = ((s32 (*)())FindNegotiatorForCookie)();
    if (t0 != 0) {
        s32 t1 = *(u32 *)t0;
        if (t1 != -1) {
            ((s32 (*)())closesocket)(t1, -1);
        }
        *(u32 *)t0 = -1;
        *(u32 *)((u8 *)t0 + 0x10) = 4;
    }
}

void NegotiateThink(Neg_020b013c *n) {
    SOCSockAddrIn from;
    s32 fromlen;
    SOCSockAddrIn addr;
    s32 len;

    fromlen = 8;
    if ((*(Glob_020b013c *)&sStatics_natneg).f1c != 0) {
        (*(Glob_020b013c *)&sStatics_natneg).f1c = NatDetectionThink(((s32 *)&sData_natneg)[2]);
        (*(Glob_020b013c *)&sStatics_natneg).f1c = NatDetectionThink(((s32 *)&sData_natneg)[1]);
    }
    if (n == NULL)
        return;
    if (n->state == 4) {
        gsDebugFormat(7, 2, 8, data_021119a8);
        RemoveNegotiator(n);
        return;
    }
    if (n->sock != -1 && CanReceiveOnSocket(n->sock)) do {
        len = recvfrom(n->sock, sRecvBuffer_natneg, 0x200, 0, &from, &fromlen);
        if (len == -1) {
            gsDebugFormat(7, 0, 8, data_021119c8, ((s32 (*)(s32))GOAGetLastError)(n->sock));
            break;
        }
        NNProcessData(sRecvBuffer_natneg, len, &from);
    } while (n->state != 4 && n->sock != -1 && CanReceiveOnSocket(n->sock));
    if ((n->state == 0 || n->state == 2) && ((u32 (*)(void))current_time)() > n->sendTime) {
        if (n->retries > n->maxRetries) {
            gsDebugFormat(7, 0, 8, data_021119e0);
            if (n->state == 0)
                StartReport((_NATNegotiator *)n, 2, -1, 0);
            else
                StartReport((_NATNegotiator *)n, 3, -1, 0);
        } else {
            n->retries++;
            if (n->state == 0)
                SendInitPackets((Neg_020afbdc *)n);
            else
                SendPingPacket((UnkStruct_020afe04 *)n);
            gsDebugFormat(7, 0, 8, data_021119f4);
        }
    }
    if (n->state == 3 && ((u32 (*)(void))current_time)() > n->sendTime) {
        addr.family = 2;
        addr.port = SWAP16(n->peerPort);
        addr.addr = n->peerIp;
        if (n->gameSock == -1)
            StartReport((_NATNegotiator *)n, 0, n->sock, (UnkStruct_020afb80_k *)&addr);
        else
            StartReport((_NATNegotiator *)n, 0, n->gameSock, (UnkStruct_020afb80_k *)&addr);
    }
    if (n->state == 1 && ((u32 (*)(void))current_time)() > n->sendTime)
        StartReport((_NATNegotiator *)n, 1, -1, 0);
    if (n->state == 5 && ((u32 (*)(void))current_time)() > n->sendTime) {
        if (n->retries > n->maxRetries) {
            gsDebugFormat(7, 0, 8, data_02111a00);
            n->cb(n->cbArg0, n->cbArg1, n->result, n->cbArg3);
            if (n->gameSock == -1)
                n->sock = -1;
            ((void (*)(s32))NNCancel)(n->f8);
            return;
        }
        SendReportPacket((Neg_020afa80 *)n);
        n->retries++;
        n->sendTime = ((u32 (*)(void))current_time)() + 1000;
        gsDebugFormat(7, 0, 8, data_021119f4);
    }
}

void NNThink(void) {
    s32 i;
    if ((*(void * *)&sStatics_natneg) == 0 || ArrayLength((*(void * *)&sStatics_natneg)) == 0) {
        NegotiateThink(0);
        return;
    }
    for (i = ArrayLength((*(void * *)&sStatics_natneg)) - 1; i >= 0; i--) {
        NegotiateThink(ArrayNth((*(void * *)&sStatics_natneg), i));
    }
}

void SendConnectAck(Neg_020b0384 *n, SockAddr_020b0384 *from) {
    Pkt_020b0384 p;
    { u8 *d = (u8 *)&p; const u8 *q = (const u8 *)&NNMagicData; d[0] = q[0]; d[1] = q[1]; d[2] = q[2]; d[3] = q[3]; d[4] = q[4]; d[5] = q[5]; }
    p.version = 3;
    p.type = 6;
    p.cookie = SWAP32(n->cookie);
    p.clientindex = n->clientIndex;
    gsDebugFormat(7, 0, 8, data_02111a18);
    ((void (*)(s32, u32, u16, void *, s32))SendPacket)(n->sock, from->addr, SWAP16(from->port), &p, 0x15);
}

#pragma thumb reset

/* PAIR TU: ProcessConnectPacket + ProcessPingPacket (adjacent in ROM, same original TU).
 * ProcessPingPacket only matches when dsi/1.1 compiles ProcessConnectPacket first in the same file:
 * the thumb `adds rX,rY,#4; ldr rX,[rX]` -> `ldr rX,[rY,#4]` fold depends on compiler
 * state left by the previous function. Integrate by replacing src/w38/ProcessConnectPacket.c. */

#pragma thumb on

void ProcessConnectPacket(_NATNegotiator *c, UnkStruct_020b0424_m *m, void *addr) {
    u16 port = m->port;
    gsDebugFormat(7, 0, 8, data_02111a30, m->f13, ((char * (*)(InAddr_020b0424))SOC_InetNtoA)(*(InAddr_020b0424 *)&m->ip), (u16)SWAP16(port));
    if (m->f13 == 0) {
        ((void (*)(_NATNegotiator *, void *))SendConnectAck)(c, addr);
    }
    if (c->state < 2) {
        if (m->f13 != 0) {
            s32 err = 4;
            if (m->f13 == 1) {
                err = 1;
            } else if (m->f13 == 2) {
                err = 2;
            }
            StartReport(c, err, -1, 0);
        } else {
            c->guessedIP = m->ip;
            c->guessedPort = SWAP16(m->port);
            c->retryCount = 0;
            c->state = 2;
            c->progressCallback(2, c->userdata);
            ((void (*)(_NATNegotiator *))SendPingPacket)(c);
        }
    }
}

void ProcessPingPacket(_NATNegotiator *c, UnkStruct_020b0424_m *m, SockAddr_020b04d0 *from) {
    if (c->state >= 2) {
        u16 port = from->port;
        gsDebugFormat(7, 0, 8, data_02111a64, ((char * (*)(InAddr_020b0424))SOC_InetNtoA)(from->ip), (u16)SWAP16(port), m->f12, m->f13);
        c->guessedIP = from->ip.addr;
        c->guessedPort = SWAP16(from->port);
        c->gotRemoteData = 1;
        if (m->f12 == 0) {
            ((void (*)(_NATNegotiator *))SendPingPacket)(c);
            return;
        }
        if (c->state == 2) {
            gsDebugFormat(7, 0, 8, data_02111a98);
            if (c->sendGotRemoteData == 0) {
                ((void (*)(_NATNegotiator *))SendPingPacket)(c);
            }
            c->state = 3;
            c->retryTime = ((u32 (*)(void))current_time)() + 5000;
            return;
        }
        if (m->f13 == 0) {
            ((void (*)(_NATNegotiator *))SendPingPacket)(c);
        }
    }
}

#pragma thumb reset

/* PAIR TU: ProcessInitPacket + NNProcessData (adjacent in ROM, same original TU).
 * NNProcessData only matches when dsi/1.1 compiles ProcessInitPacket first in the same file:
 * the thumb `adds rX,#4; ldr rX,[rX]` -> `ldr rX,[rX,#4]` fold depends on compiler state
 * left by the previous function. Integrate by replacing src/w67/ProcessInitPacket.c. */

#pragma thumb on

void ProcessInitPacket(UnkStruct_020b0594 *c, InitPacket *m, SOCSockAddrIn *from) {
    switch (m->unk_7) {
    case 1:
        if (m->porttype > 3) {
            return;
        }
        gsDebugFormat(7, 0, 8, data_02111aac, m->porttype);
        c->f14[m->porttype] = 1;
        if (c->f10 == 0 && c->f14[1] && c->f14[2] && c->f14[3] && (c->f4 == -1 || c->f14[0])) {
            c->f10 = 1;
            c->f2c = current_time() + 10000;
            c->f38(c->f10, c->f40);
        }
        break;
    case 2:
        gsDebugFormat(7, 0, 8, data_02111ac8);
        m->unk_7 = 3;
        ((void (*)(s32, u32, u16, void *, s32))SendPacket)(c->sock, from->addr, ((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00), m, 0x15);
        break;
    case 14:
        gsDebugFormat(7, 0, 8, data_02111ad4);
        c->f10 = 6;
        c->f3c(c->f44, c->f48, c->f4c, c->f40);
        if (c->f4 == -1) {
            c->sock = -1;
        }
        ((void (*)(s32))NNCancel)(c->f8);
        break;
    }
}

void NNProcessData(u8 *buf, s32 len, SOCSockAddrIn *from) {
    UnkPkt_020b0688 p;
    u8 type;
    void *c;

    if (!((BOOL (*)(u8 *))CheckMagic)(buf)) {
        return;
    }
    type = buf[7];
    gsDebugFormat(7, 0, 8, data_02111ae4, type, len, ((char * (*)(InAddr_020b0424))SOC_InetNtoA)((*(InAddr_020b0424 *)&from->addr)), (u16)(((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00)));
    if (type == 5 || type == 7) {
        if (len < 0x14) {
            return;
        }
        *(UnkB14_020b0688 *)&p = *(UnkB14_020b0688 *)buf;
        c = ((void * (*)(u32))FindNegotiatorForCookie)(HTONL(p.id));
        if (c == NULL) {
            return;
        }
        if (type == 5) {
            ((void (*)(void *, void *, void *))ProcessConnectPacket)(c, (void *)&p, (void *)from);
        } else {
            ((void (*)(void *, void *, void *))ProcessPingPacket)(c, (void *)&p, (void *)from);
        }
        return;
    }
    if (len < 0x15) {
        return;
    }
    *(UnkB15_020b0688 *)&p = *(UnkB15_020b0688 *)buf;
    c = ((void * (*)(u32))FindNegotiatorForCookie)(HTONL(p.id));
    if (c == NULL) {
        return;
    }
    ProcessInitPacket(c, (void *)&p, (void *)from);
}

#pragma thumb reset

