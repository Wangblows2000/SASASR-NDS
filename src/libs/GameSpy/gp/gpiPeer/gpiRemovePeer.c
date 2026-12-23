#include <nitro/types.h>

#pragma thumb on

extern char data_02110dbc[];

typedef struct {
    u32 f0;
    u8 pad[0xc];
    s32 f10;
    u32 f14;
} Item_020a944c;

typedef struct Conn_020a944c {
    u8 pad0[0x10];
    u32 id;
    u8 pad1[0x3c - 0x14];
    void *q;
    u8 pad2[0x4c - 0x40];
    struct Conn_020a944c *next;
} Conn_020a944c;

BOOL ArrayLength(void *q);
Item_020a944c *ArrayNth(void *q, int idx);
void ArrayDeleteAt(void *q, int idx);
void gsDebugFormat(int a, int b, int c, const char *fmt, ...);
int gpiSendServerBuddyMessage(void *p, u32 a1, s32 a2, u32 a3);
void gpiDestroyPeer(void *p, Conn_020a944c *c);

void gpiRemovePeer(u8 **p, Conn_020a944c *conn) {
    u8 *o = *p;
    Conn_020a944c *c;
    Conn_020a944c *n;
    Item_020a944c *it;
    if (conn == 0)
        return;
    if ((c = *(Conn_020a944c **)(o + 0x5d4)) == 0)
        return;
    if (c == conn) {
        *(Conn_020a944c **)(o + 0x5d4) = conn->next;
    } else {
        n = c->next;
        while (n != conn) {
            if (n == 0) {
                gsDebugFormat(1, 4, 1, data_02110dbc);
                return;
            }
            c = n;
            n = n->next;
        }
        c->next = conn->next;
    }
    while (ArrayLength(conn->q)) {
        it = ArrayNth(conn->q, 0);
        if (it->f10 < 0x64)
            gpiSendServerBuddyMessage(p, conn->id, it->f10, it->f0 + it->f14);
        ArrayDeleteAt(conn->q, 0);
    }
    gpiDestroyPeer(p, conn);
}

#pragma thumb reset
