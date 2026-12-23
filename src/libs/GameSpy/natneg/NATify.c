#include <nitro/types.h>
#include "libs/GameSpy/natneg/NATify.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/arith.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct Addr_020af424 Addr_020af424;
typedef struct Hdr_020af424 Hdr_020af424;
typedef struct Pkt_020af424 Pkt_020af424;

struct Addr_020af424 {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct Hdr_020af424 {
    u8 b[0x15];
};

struct Pkt_020af424 {
    u8 magic[6];
    u8 version;
    u8 type;
    u32 cookie;
    u8 porttype;
    u8 clientindex;
    u8 usegameport;
    u8 localip[4];
    u8 localport[2];
    u8 rest[0x4c - 0x15];
};

#pragma thumb on

u32 GetLocalIP_NATify(void) {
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

u16 GetLocalPort_NATify(s32 sock) {
    SOCSockAddrIn sa;
    s32 len = 8;
    if (((s32 (*)(s32, SOCSockAddrIn *, s32 *))getsockname)(sock, &sa, &len) == -1) return 0;
    return sa.port;
}

void LogMapping(u8 *p0) {
    if ((s32)p0 == 0) {
        gsDebugFormat(7, 0, 0x10, data_02111748);
        return;
    }
    s32 t0 = (s32)AddressToString_NATify(*(u32 *)p0, *(u16 *)((u8 *)p0 + 0x4), 0);
    s32 t1 = (s32)AddressToString_NATify(*(u32 *)((u8 *)p0 + 0x8), *(u16 *)((u8 *)p0 + 0xc), 0);
    gsDebugFormat(7, 0, 0x10, data_0211176c, t0, t1);
}

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

BOOL NatifyProcessReplies(s32 sock, NAT *neg) {
    Pkt_020af424 pkt;
    Addr_020af424 from;
    s32 fromlen;
    u32 ip;
    u16 port;
    s32 n;
    u8 type;
    u32 idx;

    fromlen = 8;
    if (sStatics_NATify.fc != 0 && sStatics_NATify.f8 != 0 && sStatics_NATify.f4 != 0 &&
        sStatics_NATify.f18 != 0 && sStatics_NATify.f0 != 0 && sStatics_NATify.f10 != 0 &&
        sStatics_NATify.f14 != 0)
        return FALSE;
    if (sock != -1 && CanReceiveOnSocket(sock)) {
        do {
            n = recvfrom(sock, sRecvBuffer_NATify, 0x200, 0, (SOCSockAddrIn *)&from, &fromlen);
            if (n == -1) {
                gsDebugFormat(7, 0, 8, data_0211178c, ((s32 (*)(s32))GOAGetLastError)(sock));
                break;
            }
            if (memcmp(sRecvBuffer_NATify, ((u8 *)&NNMagicData), 6) != 0)
                return TRUE;
            type = sRecvBuffer_NATify[7];
            if (n < 0x15)
                return TRUE;
            if (type == 2) {
                *(Hdr_020af424 *)&pkt = *(Hdr_020af424 *)sRecvBuffer_NATify;
                switch (pkt.porttype) {
                case 1:
                    sStatics_NATify.fc = 1;
                    gsDebugFormat(7, 0, 0x10, data_021117a4, AddressToString_NATify(from.addr, SWAP16(from.port), 0));
                    break;
                case 2:
                    neg->ipRestricted = 0;
                    sStatics_NATify.f8 = 1;
                    gsDebugFormat(7, 0, 0x10, data_021117c8, AddressToString_NATify(from.addr, SWAP16(from.port), 0));
                    break;
                case 3:
                    neg->portRestricted = 0;
                    sStatics_NATify.f4 = 1;
                    gsDebugFormat(7, 0, 0x10, data_021117f8, AddressToString_NATify(from.addr, SWAP16(from.port), 0));
                    break;
                }
            } else if (type == 0xb) {
                *(Hdr_020af424 *)&pkt = *(Hdr_020af424 *)sRecvBuffer_NATify;
                idx = pkt.cookie;
                pkt.cookie = SWAP32(idx);
                switch (pkt.cookie) {
                case 0:
                    sStatics_NATify.f18 = 1;
                    break;
                case 3:
                    sStatics_NATify.f0 = 1;
                    break;
                case 1:
                    sStatics_NATify.f10 = 1;
                    break;
                case 2:
                    sStatics_NATify.f14 = 1;
                    break;
                }
                neg->mappings[pkt.cookie].privateIp = GetLocalIP_NATify();
                neg->mappings[pkt.cookie].privatePort = SWAP16(GetLocalPort_NATify(sock));
                __memcpy(&ip, pkt.localip, 4);
                __memcpy(&port, pkt.localport, 2);
                neg->mappings[pkt.cookie].publicIp = ip;
                neg->mappings[pkt.cookie].publicPort = SWAP16(port);
                gsDebugFormat(7, 0, 0x10, data_02111828, pkt.cookie, AddressToString_NATify(from.addr, SWAP16(from.port), 0));
                LogMapping((u8 *)&neg->mappings[pkt.cookie]);
            }
        } while (sock != -1 && CanReceiveOnSocket(sock));
    }
    return TRUE;
}

void NatifyThink(void) {
    ((s32 (*)())NatifyProcessReplies)();
}

BOOL DetermineNatType(NAT *n) {
    s32 ipOpen;
    s32 portOpen;

    n->natType = 6;
    n->promiscuity = 4;
    n->qr2Compatible = 1;
    if (n->mappings[0].publicIp == 0 || n->mappings[1].publicIp == 0 || n->mappings[2].publicIp == 0)
        return FALSE;
    ipOpen = n->portRestricted;
    if (ipOpen == 0 && n->ipRestricted == 0 && n->mappings[0].publicIp == n->mappings[0].privateIp) {
        n->natType = 0;
    } else if (n->mappings[0].publicIp == n->mappings[0].privateIp) {
        n->natType = 1;
    } else {
        portOpen = n->ipRestricted;
        if (portOpen == 0 && ipOpen == 0 &&
            abs(n->mappings[2].publicPort - n->mappings[1].publicPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 0;
        } else if (portOpen != 0 && ipOpen == 0 &&
                   abs(n->mappings[2].publicPort - n->mappings[1].publicPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 2;
        } else if (portOpen == 0 && ipOpen != 0 &&
                   abs(n->mappings[2].publicPort - n->mappings[1].publicPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 3;
        } else if (portOpen != 0 && ipOpen != 0 &&
                   abs(n->mappings[2].publicPort - n->mappings[1].publicPort) >= 1) {
            n->natType = 5;
            n->promiscuity = 1;
        } else if (ipOpen != 0) {
            n->natType = 4;
        } else if (portOpen != 0 && ipOpen == 0) {
            n->natType = 3;
        } else if (portOpen == 0 && ipOpen == 0) {
            n->natType = 2;
        } else {
            n->natType = 6;
        }
    }
    if (n->mappings[0].publicPort == n->mappings[0].privatePort &&
        n->mappings[1].publicPort == n->mappings[1].privatePort &&
        n->mappings[2].publicPort == n->mappings[2].privatePort)
        n->mappingScheme = 1;
    else if (n->mappings[0].publicPort == n->mappings[1].publicPort &&
             n->mappings[1].publicPort == n->mappings[2].publicPort)
        n->mappingScheme = 2;
    else if (n->mappings[0].publicPort == n->mappings[0].privatePort &&
             n->mappings[2].publicPort - n->mappings[1].publicPort == 1)
        n->mappingScheme = 4;
    else if (n->mappings[2].publicPort - n->mappings[1].publicPort == 1)
        n->mappingScheme = 3;
    else
        n->mappingScheme = 0;
    if (n->mappings[3].publicPort != 0 && n->mappings[0].publicPort != n->mappings[3].publicPort)
        n->qr2Compatible = 0;
    return TRUE;
}

#pragma thumb reset

