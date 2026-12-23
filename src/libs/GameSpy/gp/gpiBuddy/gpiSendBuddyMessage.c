#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x20];
    u16 f20;
} C_020a5120;

typedef struct {
    u8 pad0[0xc];
    C_020a5120 *c;
    u8 pad10[0x1c - 0x10];
    s32 f1c;
} Item_020a5120;

typedef struct {
    s32 f0;
} Conn_020a5120;

Conn_020a5120 *gpiGetPeerByProfile(u8 **p, u32 id);
BOOL gpiGetProfile(u8 **p, u32 id, Item_020a5120 **out);
int gpiSendServerBuddyMessage(u8 **p, u32 a1, s32 a2, u32 a3);
Conn_020a5120 *gpiAddPeer(u8 **p, u32 id, u32 a2);
int gpiPeerGetSig(u8 **p, Conn_020a5120 *c);
int gpiPeerStartConnect(u8 **p, Conn_020a5120 *c);
void gpiPeerAddOp(Conn_020a5120 *c, s32 a);
int gpiPeerAddMessage(u8 **p, Conn_020a5120 *c, s32 a2, u32 a3);

int gpiSendBuddyMessage(u8 **p, u32 a1, s32 a2, u32 a3, s32 a4, s32 a5) {
    Item_020a5120 *it;
    Conn_020a5120 *c;
    int r;
    c = gpiGetPeerByProfile(p, a1);
    if (c == 0) {
        if (!gpiGetProfile(p, a1, &it) || it->c == 0 || it->c->f20 == 0) {
            if (a4 == 0xb00)
                return 3;
            return gpiSendServerBuddyMessage(p, a1, a2, a3);
        }
        c = gpiAddPeer(p, a1, 1);
        if (c == 0)
            return 1;
        if (it->f1c == 0) {
            r = gpiPeerGetSig(p, c);
            if (r != 0)
                return r;
        } else {
            r = gpiPeerStartConnect(p, c);
            if (r != 0)
                return r;
        }
    } else if (c->f0 == 0x6a && gpiGetProfile(p, a1, &it)) {
        if (it->c != 0)
            it->c->f20 = 0;
        if (a4 == 0xb00)
            return 3;
        if (a2 < 100)
            return gpiSendServerBuddyMessage(p, a1, a2, a3);
    }
    if (a5 != 0)
        gpiPeerAddOp(c, a5);
    r = gpiPeerAddMessage(p, c, a2, a3);
    if (r != 0)
        return r;
    return 0;
}

#pragma thumb reset
