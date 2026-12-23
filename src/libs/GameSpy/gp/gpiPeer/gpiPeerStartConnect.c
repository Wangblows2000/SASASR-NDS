#include <nitro/types.h>

#pragma thumb on

extern char data_02110cec[];
extern char data_02110dfc[];
void gpiSetErrorString(void *p, const char *msg);
void gpiSetError(void *p, int code, const char *msg);
void gpiCallErrorCallback(void *p, u32 a, s32 type);
void gsUdpEngineGetPeerState(u32 sock, u16 port, s32 *st);
int gsUdpEngineStartTalkingToPeer(u32 sock, u16 port, void *buf, int timeout);

typedef struct {
    u8 pad[0x1c];
    u32 sock;
    u16 port;
} Addr_020a963c;

typedef struct {
    u8 pad[0xc];
    Addr_020a963c *addr;
} Item_020a963c;

typedef struct {
    s32 state;
    u8 pad0[4];
    u32 sock;
    u16 port;
    u8 pad1[2];
    u32 id;
} Conn_020a963c;

BOOL gpiGetProfile(void *p, u32 id, Item_020a963c **out);

int gpiPeerStartConnect(u8 **p, Conn_020a963c *c) {
    u8 *o = *p;
    Item_020a963c *it;
    s32 st;
    if (!gpiGetProfile(p, c->id, &it)) {
        gpiSetErrorString(p, data_02110cec);
        return 3;
    }
    if (it->addr != 0) {
        gsUdpEngineGetPeerState(it->addr->sock, it->addr->port, &st);
        if (st != 1 || st != 0) {
            if (gsUdpEngineStartTalkingToPeer(it->addr->sock, it->addr->port, o + 0x220, 10000) != 5) {
                gpiSetError(p, 5, data_02110dfc);
                gpiCallErrorCallback(p, 3, 0);
                return 3;
            }
        }
        c->sock = it->addr->sock;
        c->port = it->addr->port;
    }
    c->state = 0x67;
    return 0;
}

#pragma thumb reset
