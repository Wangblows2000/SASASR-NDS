#include <nitro/types.h>

#pragma thumb on

extern char data_02110de0[];

typedef struct Conn_020a94dc {
    s32 state;
    u8 pad4[0xc];
    u32 id;
    s32 timeout;
    u8 pad18[0x4c - 0x18];
    struct Conn_020a94dc *next;
} Conn_020a94dc;

void gsUdpEngineThink(void);
int gpiProcessPeer(void *p, Conn_020a94dc *c);
s32 gsiTimeInSec(u32 *out);
void gsDebugFormat(int a, int b, int c, const char *fmt, ...);
void gpiRemovePeer(void *p, Conn_020a94dc *c);

/* Processes every connection and frees the closed, failed and timed-out ones. */
int gpiProcessPeers(u8 **p) {
    u8 *o = *p;
    Conn_020a94dc *c;
    Conn_020a94dc *next;
    gsUdpEngineThink();
    for (c = *(Conn_020a94dc **)(o + 0x5d4); c != 0; c = next) {
        next = c->next;
        if (c->state == 0x6a) {
            gsDebugFormat(1, 4, 8, data_02110de0, c->id);
            gpiRemovePeer(p, c);
        } else {
            int r = gpiProcessPeer(p, c);
            if (c->state == 0x6a || r != 0 || gsiTimeInSec(NULL) > c->timeout) {
                gsDebugFormat(1, 4, 8, data_02110de0, c->id);
                gpiRemovePeer(p, c);
            }
        }
    }
    return 0;
}

#pragma thumb reset
