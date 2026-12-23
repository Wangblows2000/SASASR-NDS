#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *cb;
    void *param;
} Cb_020a911c;

typedef struct {
    u8 pad0[0x1c0];
    Cb_020a911c cbs[2];     /* 0x1c0 */
} GP_020a911c;

typedef struct {
    char *data;
    s32 cap;
    s32 len;
    s32 pos;
} Buf_020a911c;

typedef struct {
    s32 state;              /* 0x00 */
    u8 pad4[4];
    u32 ip;                 /* 0x08 */
    u16 port;               /* 0x0c */
    u8 padE[2];
    s32 profile;            /* 0x10 */
    s32 timeout;            /* 0x14 */
    u8 pad18[4];
    Buf_020a911c in;        /* 0x1c */
    Buf_020a911c out;       /* 0x2c */
} Peer_020a911c;

typedef struct {
    s32 profile;
    s32 time;
    char *msg;
} Arg_020a911c;

extern char data_02110d8c[];
extern char data_02110d9c[];

int gpiSendBufferToPeer(GP_020a911c **p, u32 ip, u16 port, Buf_020a911c *b, s32 *err, int f);
int gpiPeerSendMessages(GP_020a911c **p, Peer_020a911c *c);
s32 gsiTimeInSec(s32 a);
int gpiReadMessageFromBuffer(GP_020a911c **p, Buf_020a911c *b, char **body, s32 *code, s32 *size);
void *gsimalloc(u32 size);
void gpiSetErrorString(GP_020a911c **p, const char *msg);
char *goastrdup(const char *s);
int gpiAddCallback(GP_020a911c **p, Cb_020a911c cb, void *arg, void *op, s32 type);
int gpiSendBuddyMessage(GP_020a911c **p, s32 a1, s32 a2, const char *a3, s32 a4, s32 a5);
int gpiBuddyHandleKeyRequest(GP_020a911c **p, Peer_020a911c *c, char *body);
int gpiBuddyHandleKeyReply(GP_020a911c **p, Peer_020a911c *c, char *body);
void gpiHandleTransferMessage(GP_020a911c **p, Peer_020a911c *c, s32 code, char *data, char *body, s32 size);
void gpiClipBufferToPosition(GP_020a911c **p, Buf_020a911c *b);
void gsUdpEngineGetPeerState(u32 ip, u16 port, s32 *st);

int gpiProcessPeerConnected(GP_020a911c **p, Peer_020a911c *c) {
    s32 st;
    s32 err;
    Cb_020a911c cb1;
    char *body;
    s32 code;
    s32 size;
    Cb_020a911c cb5;
    GP_020a911c *o;
    Arg_020a911c *arg;
    int r;

    o = *p;
    if (c == NULL)
        return 3;
    if (c->out.len != 0) {
        r = gpiSendBufferToPeer(p, c->ip, c->port, &c->out, &err, 1);
        if (err != 0 || r != 0) {
            c->state = 0x6a;
            return 0;
        }
    }
    if (c->out.len == 0) {
        r = gpiPeerSendMessages(p, c);
        if (r != 0)
            return r;
        if (c->state == 0x6a)
            return 0;
    }
    if (c->in.len > 0)
        c->timeout = gsiTimeInSec(0) + 10000;
    do {
        r = gpiReadMessageFromBuffer(p, &c->in, &body, &code, &size);
        if (r != 0)
            return r;
        if (body != NULL) {
            switch (code) {
            case 1:
                cb1.cb = o->cbs[0].cb;
                cb1.param = o->cbs[0].param;
                if (cb1.cb != NULL) {
                    arg = gsimalloc(0xc);
                    if (arg == NULL) {
                        gpiSetErrorString(p, data_02110d8c);
                        return 1;
                    }
                    arg->profile = c->profile;
                    arg->msg = goastrdup(body);
                    arg->time = gsiTimeInSec(0);
                    r = gpiAddCallback(p, cb1, arg, NULL, 2);
                    if (r != 0)
                        return r;
                }
                break;
            case 5:
                cb5.cb = o->cbs[1].cb;
                cb5.param = o->cbs[1].param;
                if (cb5.cb != NULL) {
                    arg = gsimalloc(0xc);
                    if (arg == NULL) {
                        gpiSetErrorString(p, data_02110d8c);
                        return 1;
                    }
                    arg->profile = c->profile;
                    arg->msg = goastrdup(body);
                    arg->time = gsiTimeInSec(0);
                    r = gpiAddCallback(p, cb5, arg, NULL, 2);
                    if (r != 0)
                        return r;
                }
                break;
            case 0x66:
                gpiSendBuddyMessage(p, c->profile, 0x67, data_02110d9c, 0, 0);
                break;
            case 0x68:
                r = gpiBuddyHandleKeyRequest(p, c, body);
                if (r != 0)
                    return r;
                break;
            case 0x69:
                r = gpiBuddyHandleKeyReply(p, c, body);
                if (r != 0)
                    return r;
                break;
            case 0xc8:
            case 0xc9:
            case 0xca:
            case 0xcb:
            case 0xcc:
            case 0xcd:
            case 0xce:
            case 0xcf:
            case 0xd0:
                gpiHandleTransferMessage(p, c, code, c->in.data, body, size);
                break;
            }
            gpiClipBufferToPosition(p, &c->in);
        }
    } while (body != NULL);
    gsUdpEngineGetPeerState(c->ip, c->port, &st);
    if (st == 3)
        c->state = 0x6a;
    return 0;
}

#pragma thumb reset
