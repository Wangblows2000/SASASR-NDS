#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[8];
    s32 len;
    s32 pos;
} Item_020a90a4;

typedef struct {
    s32 state;
    u8 pad0[4];
    u32 sock;
    u16 port;
    u8 pad1[0x34 - 0xe];
    u32 f34;
    u8 pad2[4];
    void *q;
} Conn_020a90a4;

BOOL ArrayLength(void *q);
Item_020a90a4 *ArrayNth(void *q, int idx);
void ArrayDeleteAt(void *q, int idx);
int gpiSendBufferToPeer(void *p, u32 sock, u16 port, Item_020a90a4 *it, s32 *err, int f);

int gpiPeerSendMessages(void *p, Conn_020a90a4 *c) {
    Item_020a90a4 *it;
    s32 err;
    int r;
    if (c == 0)
        return 3;
    if (c->f34 != 0)
        return 0;
    while (ArrayLength(c->q)) {
        it = ArrayNth(c->q, 0);
        r = gpiSendBufferToPeer(p, c->sock, c->port, it, &err, 0);
        if (err != 0 || r != 0) {
            c->state = 0x6a;
            return 0;
        }
        if (it->pos != it->len)
            break;
        ArrayDeleteAt(c->q, 0);
    }
    return 0;
}

#pragma thumb reset
