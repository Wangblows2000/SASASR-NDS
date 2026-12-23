#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b25f0;

typedef struct UnkReq_020b25f0 {
    u32 f0;
    u16 f4;
    u8 pad6[2];
    u32 f8;
    u16 fc;
    u8 pade[2];
    u32 f10;
    u8 f14;
    u8 f15;
    u8 pad16[0xe];
    struct UnkReq_020b25f0 *next;
} UnkReq_020b25f0;

typedef struct {
    s32 f0;
    u8 pad4[4];
    UnkReq_020b25f0 *f8;
    u8 padc[0x14];
    s32 f20;
    u8 pad24[4];
    u32 f28;
} UnkStruct_020b25f0;

BOOL CanReceiveOnSocket(s32 sock);
s32 recvfrom(s32 sock, void *buf, s32 len, s32 flags, UnkAddr_020b25f0 *from, s32 *fromlen);
BOOL ParseSingleICMPReply(UnkStruct_020b25f0 *c, UnkReq_020b25f0 *r, char *buf, s32 len);
void ParseSingleQR2Reply(UnkStruct_020b25f0 *c, UnkReq_020b25f0 *r, char *buf, s32 len);
void ParseSingleGOAReply(UnkStruct_020b25f0 *c, UnkReq_020b25f0 *r, char *buf, s32 len);

void ProcessIncomingReplies(UnkStruct_020b25f0 *c, BOOL listen) {
    char buf[0x800];
    UnkAddr_020b25f0 from;
    s32 fromlen = 8;
    s32 sock = 0;
    s32 n;
    UnkReq_020b25f0 *r;

    if (!listen) {
        sock = c->f20;
    }
    while (CanReceiveOnSocket(sock)) {
        n = recvfrom(sock, buf, 0x7ff, 0, &from, &fromlen);
        if (n == -1) {
            break;
        }
        buf[n] = 0;
        for (r = c->f8; r != NULL; r = r->next) {
            if ((listen && (r->f15 & 8) && r->f10 == from.addr) ||
                (r->f0 == from.addr && (r->f4 == from.port || listen)) ||
                (r->f0 == c->f28 && (r->f15 & 2) && r->f8 == from.addr && r->fc == from.port)) {
                if (listen) {
                    if (ParseSingleICMPReply(c, r, buf, n)) {
                        break;
                    }
                } else {
                    if (c->f0 == 1) {
                        ParseSingleQR2Reply(c, r, buf, n);
                    } else {
                        ParseSingleGOAReply(c, r, buf, n);
                    }
                    break;
                }
            }
        }
    }
}

#pragma thumb reset
