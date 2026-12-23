#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b4d54;

typedef struct UnkStruct_020b4d54 {
    s32 f0;
    u8 pad4[0x484];
    void (*cb)(struct UnkStruct_020b4d54 *, s32, s32, void *);
    u8 pad48c[8];
    void *cbArg;
    u8 pad498[0x21c];
    s32 sock;
    u32 f6b8;
} UnkStruct_020b4d54;

extern s32 SBNullServer;

BOOL CanReceiveOnSocket(s32 sock);
s32 recvfrom(s32 sock, void *buf, s32 len, s32 flags, UnkAddr_020b4d54 *from, s32 *fromlen);
s32 SBServerListFindServerByIP(UnkStruct_020b4d54 *c, u32 addr, u16 port);
void *SBAllocServer(UnkStruct_020b4d54 *c, u32 addr, u16 port);
BOOL SBIsNullServer(void *r);
void SBServerSetFlags(void *r, s32 x);
void SBServerListAppendServer(UnkStruct_020b4d54 *c, void *r);
u32 current_time(void);
void closesocket(s32 sock);

s32 ProcessLanData(UnkStruct_020b4d54 *c) {
    u8 buf[1500];
    UnkAddr_020b4d54 from;
    s32 fromlen = 8;
    void *r;

    while (CanReceiveOnSocket(c->sock)) {
        if (recvfrom(c->sock, buf, 1499, 0, &from, &fromlen) == -1) {
            continue;
        }
        if (SBServerListFindServerByIP(c, from.addr, from.port) != -1) {
            continue;
        }
        r = SBAllocServer(c, from.addr, from.port);
        if (SBIsNullServer(r)) {
            return 5;
        }
        SBServerSetFlags(r, 0x11);
        SBServerListAppendServer(c, r);
    }
    if (current_time() - c->f6b8 > 2000) {
        closesocket(c->sock);
        c->sock = -1;
        c->f0 = 1;
        c->cb(c, 3, SBNullServer, c->cbArg);
    }
    return 0;
}

#pragma thumb reset
