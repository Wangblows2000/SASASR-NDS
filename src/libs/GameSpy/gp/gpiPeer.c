#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiPeer.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsUdpEngine.h"
#include "libs/GameSpy/common/md5c.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiInfo.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiTransfer.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct Arg_020a911c Arg_020a911c;
typedef struct Conn_020a989c Conn_020a989c;
typedef struct Ctx_020a9358 Ctx_020a9358;
typedef struct InAddr_020a9860 InAddr_020a9860;
typedef struct InAddr_020a989c InAddr_020a989c;
typedef struct InAddr_020a997c InAddr_020a997c;

struct Ctx_020a9358 {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
};

struct InAddr_020a997c { u32 addr; };

struct InAddr_020a9860 { u32 addr; };

struct Conn_020a989c {
    s32 state;
    u8 pad4[4];
    u32 ip;
    u16 port;
    u8 padE[0x1c - 0xe];
    char *buf;
    s32 cap;
    s32 used;
};

struct InAddr_020a989c {
    u32 addr;
};

struct Arg_020a911c {
    s32 profile;
    s32 time;
    char *msg;
};

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

s32 gpiProcessPeerInitiatingConnection(Conn_020a8d0c **conn, GPIPeer *op) {
    s32 closed;
    GPIProfile *prof;
    s32 state;
    Conn_020a8d0c *o = *conn;
    char *str = NULL;
    GPIPeer *it;
    BOOL last;
    s32 r;

    if (op == NULL)
        return 3;
    if (op->state == 0x6a || op->state == 0x64)
        return 3;
    switch (op->state) {
    case 0x65:
        break;
    case 0x66:
        gsDebugFormat(1, 3, 0x1f, data_02110cc0, op->profile);
        r = gpiPeerStartConnect((u8 **)conn, op);
        if (r != 0)
            return r;
        break;
    case 0x67:
        gsUdpEngineGetPeerState(op->ip, op->port, &state);
        if (state != 1)
            break;
        last = TRUE;
        if (!gpiGetProfile((W36Obj *)conn, op->profile, (void **)&prof)) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110cec);
            return 3;
        }
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, data_02110d08);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, data_02110d10);
        gpiAppendIntToBuffer(conn, &op->outputBuffer, o->f1a0);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, data_02110d18);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, o->nick);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, data_02110d20);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, prof->peerSig);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &op->outputBuffer, data_02110d28);
        for (it = o->ops; it != NULL; it = it->pnext) {
            if (it->profile == op->profile && it != op && it->state <= 0x67)
                last = FALSE;
        }
        if (last) {
            gsifree((s32)prof->peerSig);
            prof->peerSig = NULL;
            if (gpiCanFreeProfile((u8 *)prof))
                gpiRemoveProfile((u8 *)conn, (s32)prof);
        }
        op->state = 0x68;
        break;
    case 0x68:
        if (op->inputBuffer.buffer != NULL)
            str = strstr(op->inputBuffer.buffer, data_02110d28);
        if (str == NULL)
            break;
        *str = '\0';
        str = op->inputBuffer.buffer;
        if (strncmp(str, data_02110d30, 7) == 0) {
            if (++op->nackCount > 1) {
                gpiSetErrorString((u8 *)conn, (s32)data_02110d38);
                return 3;
            }
            r = gpiPeerGetSig(conn, op);
            if (r != 0)
                return r;
        } else if (strncmp(str, data_02110d5c, 6) != 0) {
            gpiSetErrorString((u8 *)conn, (s32)data_02110d64);
            return 3;
        }
        op->state = 0x69;
        op->inputBuffer.len = 0;
        break;
    }
    if (op->outputBuffer.len > 0) {
        r = gpiSendBufferToPeer((u8 **)conn, op->ip, op->port, &op->outputBuffer, &closed, 1);
        if (closed || r != 0)
            op->state = 0x6a;
    }
    return 0;
}

int gpiProcessPeerAcceptingConnection(u8 **p, GPIPeer *c) {
    char str[0x103];
    char pid[0x10];
    char nick[0x1f];
    char sig[0x21];
    char hash[0x21];
    s32 st;
    s32 tmp;
    u8 *o;
    char *q;
    char *s;
    s32 num;
    o = *p;
    if (c->state != 0x68)
        return 3;
    gsUdpEngineGetPeerState(c->ip, c->port, &st);
    if (st == 3) {
        c->state = 0x6a;
        return 0;
    }
    q = strstr(c->inputBuffer.buffer, data_02110d28);
    if (q != 0) {
        *q = 0;
        s = c->inputBuffer.buffer;
        if (strncmp(s, data_02110d08, 6) == 0) {
            if (!gpiValueForKey(s, data_02110d10, pid, 0x10)) {
                c->state = 0x6a;
                return 0;
            }
            num = ((int (*)(const char *))atoi)(pid);
            if (!gpiValueForKey(c->inputBuffer.buffer, data_02110d18, nick, 0x1f)) {
                c->state = 0x6a;
                return 0;
            }
            if (!gpiValueForKey(c->inputBuffer.buffer, data_02110d20, sig, 0x21)) {
                c->state = 0x6a;
                return 0;
            }
            OS_SPrintf(str, data_02110d84, o + 0x177, *(s32 *)(o + 0x1a0), num);
            MD5Digest(str, strlen(str), hash);
            if (strcmp(sig, hash) != 0) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(p, ((u8 *)&c->outputBuffer), data_02110d30);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(p, ((u8 *)&c->outputBuffer), data_02110d28);
                gpiSendBufferToPeer(p, c->ip, c->port, (GPIBuffer *)((u8 *)&c->outputBuffer), &tmp, 1);
                c->state = 0x6a;
                return 0;
            }
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(p, ((u8 *)&c->outputBuffer), data_02110d5c);
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(p, ((u8 *)&c->outputBuffer), data_02110d28);
            c->state = 0x69;
            c->profile = num;
        } else {
            c->state = 0x6a;
            return 0;
        }
        c->inputBuffer.len = 0;
    }
    return 0;
}

int gpiPeerSendMessages(void *p, GPIPeer *c) {
    GPIBuffer *it;
    s32 err;
    int r;
    if (c == 0)
        return 3;
    if (c->outputBuffer.len != 0)
        return 0;
    while (ArrayLength((u8 *)c->messages)) {
        it = ArrayNth(c->messages, 0);
        r = gpiSendBufferToPeer(p, c->ip, c->port, it, &err, 0);
        if (err != 0 || r != 0) {
            c->state = 0x6a;
            return 0;
        }
        if (it->pos != it->len)
            break;
        ArrayDeleteAt((s32)c->messages, 0);
    }
    return 0;
}

int gpiProcessPeerConnected(GP_020a911c **p, GPIPeer *c) {
    s32 st;
    s32 err;
    GPICallback cb1;
    char *body;
    s32 code;
    s32 size;
    GPICallback cb5;
    GP_020a911c *o;
    Arg_020a911c *arg;
    int r;

    o = *p;
    if (c == NULL)
        return 3;
    if (c->outputBuffer.len != 0) {
        r = gpiSendBufferToPeer((u8 **)p, c->ip, c->port, &c->outputBuffer, &err, 1);
        if (err != 0 || r != 0) {
            c->state = 0x6a;
            return 0;
        }
    }
    if (c->outputBuffer.len == 0) {
        r = gpiPeerSendMessages(p, c);
        if (r != 0)
            return r;
        if (c->state == 0x6a)
            return 0;
    }
    if (c->inputBuffer.len > 0)
        c->timeout = ((s32 (*)(s32))gsiTimeInSec)(0) + 10000;
    do {
        r = gpiReadMessageFromBuffer(p, &c->inputBuffer, &body, &code, &size);
        if (r != 0)
            return r;
        if (body != NULL) {
            switch (code) {
            case 1:
                cb1.callback = o->cbs[0].callback;
                cb1.param = o->cbs[0].param;
                if (cb1.callback != NULL) {
                    arg = ((void * (*)(u32))gsimalloc)(0xc);
                    if (arg == NULL) {
                        gpiSetErrorString((u8 *)p, (s32)data_02110d8c);
                        return 1;
                    }
                    arg->profile = c->profile;
                    arg->msg = (char *)goastrdup((s32)body);
                    arg->time = ((s32 (*)(s32))gsiTimeInSec)(0);
                    r = gpiAddCallback((u8 **)p, cb1, arg, NULL, 2);
                    if (r != 0)
                        return r;
                }
                break;
            case 5:
                cb5.callback = o->cbs[1].callback;
                cb5.param = o->cbs[1].param;
                if (cb5.callback != NULL) {
                    arg = ((void * (*)(u32))gsimalloc)(0xc);
                    if (arg == NULL) {
                        gpiSetErrorString((u8 *)p, (s32)data_02110d8c);
                        return 1;
                    }
                    arg->profile = c->profile;
                    arg->msg = (char *)goastrdup((s32)body);
                    arg->time = ((s32 (*)(s32))gsiTimeInSec)(0);
                    r = gpiAddCallback((u8 **)p, cb5, arg, NULL, 2);
                    if (r != 0)
                        return r;
                }
                break;
            case 0x66:
                gpiSendBuddyMessage((u8 **)p, c->profile, 0x67, (u32)data_02110d9c, 0, 0);
                break;
            case 0x68:
                r = ((int (*)(GP_020a911c **, GPIPeer *, char *))gpiBuddyHandleKeyRequest)(p, c, body);
                if (r != 0)
                    return r;
                break;
            case 0x69:
                r = gpiBuddyHandleKeyReply((W97Conn_gpiBuddyHandleKeyReply **)p, c, body);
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
                ((void (*)(GP_020a911c **, GPIPeer *, s32, char *, char *, s32))gpiHandleTransferMessage)(p, c, code, c->inputBuffer.buffer, body, size);
                break;
            }
            gpiClipBufferToPosition(p, &c->inputBuffer);
        }
    } while (body != NULL);
    gsUdpEngineGetPeerState(c->ip, c->port, &st);
    if (st == 3)
        c->state = 0x6a;
    return 0;
}

void gpiCheckTimedOutPeerOperations(void *p, GPIPeer *c) {
    GPIPeerOp *n = c->peerOpQueue.first;
    if (c == 0)
        return;
    for (; n != 0 && n != c->peerOpQueue.last; n = n->next) {
        if (n->state == 2)
            continue;
        if (((u32 (*)(void))current_time)() <= n->timeout)
            continue;
        if ((u32)n->callback == 0)
            continue;
        if (n->type == 0x68) {
            Ctx_020a9358 *x = ((void * (*)(u32))gsimalloc)(0x10);
            GPICallback h;
            (*(u32 *)&h.callback) = (u32)n->callback;
            (*(u32 *)&h.param) = (u32)n->userData;
            x->b = 0;
            x->d = 0;
            x->c = 0;
            x->a = (u32)c->profile;
            gpiAddCallback(p, h, x, 0, 0);
        }
        gsDebugFormat(1, 4, 8, data_02110da0);
        gpiPeerRemoveOp((UnkList_020a9a44 *)c, (GTI2Socket *)n);
    }
}

int gpiProcessPeer(void *p, GPIPeer *r) {
    int ret = 0;
    if (r->state == 0x64)
        return 3;
    if (r->state != 0x69) {
        if (r->initiated != 0)
            ret = gpiProcessPeerInitiatingConnection(p, r);
        else
            ret = gpiProcessPeerAcceptingConnection(p, r);
    }
    if (ret == 0 && r->state == 0x69) {
        ret = gpiProcessPeerConnected(p, r);
        gpiCheckTimedOutPeerOperations(p, r);
    }
    return ret;
}

void gpiDestroyPeer(s32 p0, u8 *p1) {
    gsifree(*(u32 *)((u8 *)p1 + 0x1c));
    s32 t0 = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    gsifree(t0);
    s32 t1 = *(u32 *)((u8 *)p1 + 0x3c);
    *(u32 *)((u8 *)p1 + 0x2c) = 0;
    if (t1 != 0) {
        ArrayFree((DArrayImplementation *)t1);
        *(u32 *)((u8 *)p1 + 0x3c) = 0;
    }
    gsifree((s32)p1);
}

void gpiRemovePeer(u8 **p, GPIPeer *conn) {
    u8 *o = *p;
    GPIPeer *c;
    GPIPeer *n;
    GPIPeerOp *it;
    if (conn == 0)
        return;
    if ((c = *(GPIPeer **)(o + 0x5d4)) == 0)
        return;
    if (c == conn) {
        *(GPIPeer **)(o + 0x5d4) = conn->pnext;
    } else {
        n = c->pnext;
        while (n != conn) {
            if (n == 0) {
                gsDebugFormat(1, 4, 1, data_02110dbc);
                return;
            }
            c = n;
            n = n->pnext;
        }
        c->pnext = conn->pnext;
    }
    while (ArrayLength((u8 *)conn->messages)) {
        it = ArrayNth(conn->messages, 0);
        if (it->type < 0x64)
            gpiSendServerBuddyMessage(p, conn->profile, it->type, (const char *)(it->state + it->timeout));
        ArrayDeleteAt((s32)conn->messages, 0);
    }
    gpiDestroyPeer((s32)p, (u8 *)conn);
}

/* Processes every connection and frees the closed, failed and timed-out ones. */
int gpiProcessPeers(u8 **p) {
    u8 *o = *p;
    GPIPeer *c;
    GPIPeer *next;
    gsUdpEngineThink();
    for (c = *(GPIPeer **)(o + 0x5d4); c != 0; c = next) {
        next = c->pnext;
        if (c->state == 0x6a) {
            gsDebugFormat(1, 4, 8, data_02110de0, c->profile);
            gpiRemovePeer(p, c);
        } else {
            int r = gpiProcessPeer(p, c);
            if (c->state == 0x6a || r != 0 || ((s32 (*)(u32 *))gsiTimeInSec)(NULL) > c->timeout) {
                gsDebugFormat(1, 4, 8, data_02110de0, c->profile);
                gpiRemovePeer(p, c);
            }
        }
    }
    return 0;
}

GPIPeer *gpiGetPeerByProfile(u8 **p, u32 id) {
    GPIPeer *c;
    for (c = *(GPIPeer **)(*p + 0x5d4); c != 0; c = c->pnext) {
        if (c->profile == id)
            return c;
    }
    return 0;
}

GPIPeer *gpiGetPeerByAddr(u8 **p, u32 sock, u16 port) {
    u8 *o = *p;
    GPIPeer *c;
    if (sock == 0 && port == 0)
        return 0;
    for (c = *(GPIPeer **)(o + 0x5d4); c != 0; c = c->pnext) {
        if (c->ip == sock && c->port == port)
            return c;
    }
    return 0;
}

void gpiFreeMessage(u8 *p0) {
    gsifree(*(u32 *)p0);
    *(u32 *)p0 = 0;
}

GPIPeer *gpiAddPeer(u8 **p, u32 id, u32 a2) {
    u8 *o = *p;
    GPIPeer *c = ((void * (*)(u32))gsimalloc)(0x50);
    if (c == 0)
        return 0;
    ((void (*)(void *, int, u32))memset)(c, 0, 0x50);
    c->state = 0x64;
    c->initiated = a2;
    c->profile = id;
    c->timeout = gsiTimeInSec(0) + 10000;
    c->pnext = *(GPIPeer **)(o + 0x5d4);
    c->messages = ((void * (*)(int, int, void (*)(void)))ArrayNew)(0x18, 0, ((void (*)(void))gpiFreeMessage));
    *(GPIPeer **)(o + 0x5d4) = c;
    c->peerOpQueue.first = 0;
    c->peerOpQueue.last = 0;
    c->peerOpQueue.opList = 0;
    return c;
}

int gpiPeerGetSig(void *p, GPIPeer *c) {
    GPIOperation *r;
    int ret = gpiAddOperation(p, 2, 0, &r, 0, 0, 0);
    if (ret != 0)
        return ret;
    ret = gpiSendGetInfo(p, c->profile, r->id);
    if (ret != 0)
        return ret;
    c->state = 0x65;
    return 0;
}

int gpiPeerStartConnect(u8 **p, GPIPeer *c) {
    u8 *o = *p;
    GPIProfile *it;
    s32 st;
    if (!gpiGetProfile((W36Obj *)p, c->profile, (void **)&it)) {
        gpiSetErrorString((u8 *)p, (s32)data_02110cec);
        return 3;
    }
    if (it->buddyStatusInfo != 0) {
        gsUdpEngineGetPeerState(it->buddyStatusInfo->buddyIp, it->buddyStatusInfo->buddyPort, &st);
        if (st != 1 || st != 0) {
            if (gsUdpEngineStartTalkingToPeer(it->buddyStatusInfo->buddyIp, it->buddyStatusInfo->buddyPort, o + 0x220, (void *)10000) != 5) {
                gpiSetError((u8 *)p, 5, (s32)data_02110dfc);
                gpiCallErrorCallback(p, 3, 0);
                return 3;
            }
        }
        c->ip = it->buddyStatusInfo->buddyIp;
        c->port = it->buddyStatusInfo->buddyPort;
    }
    c->state = 0x67;
    return 0;
}

int gpiPeerAddMessage(u8 **p, GPIPeer *c, u32 type, const char *s) {
    u32 len;
    int r;
    if (c == 0)
        return 3;
    if (s == 0)
        return 3;
    len = strlen(s);
    {
    GPIMessage b = {0};
    b.type = type;
    if ((r = ((int (*)(u8 **, GPIMessage *, const char *))gpiAppendStringToBuffer)(p, &b, data_02110e34)) != 0)
        return r;
    if ((r = ((int (*)(u8 **, GPIMessage *, u32))gpiAppendIntToBuffer)(p, &b, type)) != 0)
        return r;
    if ((r = ((int (*)(u8 **, GPIMessage *, const char *))gpiAppendStringToBuffer)(p, &b, data_02110e38)) != 0)
        return r;
    if ((r = ((int (*)(u8 **, GPIMessage *, u32))gpiAppendIntToBuffer)(p, &b, len)) != 0)
        return r;
    if ((r = ((int (*)(u8 **, GPIMessage *, const char *))gpiAppendStringToBuffer)(p, &b, data_02110e40)) != 0)
        return r;
    b.start = b.buffer.len;
    if ((r = gpiAppendStringToBufferLen(p, &b, s, len)) != 0)
        return r;
    if ((r = gpiAppendCharToBuffer(p, &b, 0)) != 0)
        return r;
    ArrayAppend((u8 *)c->messages, (s32)&b);
    c->timeout = gsiTimeInSec(0) + 10000;
    return 0;
    }
}

int gpiPeerStartTransferMessage(void *p, void *c, int a2, Ver_020a97a0 *v) {
    char buf[0x40];
    u32 b = v->b;
    u32 a = v->a;
    u32 cc = v->c;
    if (v == 0)
        return 3;
    OS_SPrintf(buf, data_02110e48, a2, a, b, cc);
    return ((int (*)(void *, void *, const char *))gpiSendOrBufferString)(p, c, buf);
}

int gpiPeerFinishTransferMessage(void *p, GPIPeer *c, const char *data, s32 len) {
    char buf[0x20];
    int r;
    if (c == 0)
        return 3;
    if (data == 0)
        data = data_02110e5c;
    if (len == -1)
        len = strlen(data);
    OS_SPrintf(buf, data_02110e60, len);
    r = ((int (*)(void *, void *, const char *))gpiSendOrBufferString)(p, c, buf);
    if (r != 0)
        return r;
    r = gpiSendOrBufferStringLenToPeer(p, c, data, len);
    if (r != 0)
        return r;
    r = ((int (*)(void *, void *, int))func_020a590c)(p, c, 0);
    if (r != 0)
        return r;
    c->timeout = gsiTimeInSec(0) + 10000;
    return 0;
}

static inline InAddr_020a9860 MkAddr_020a9860(u32 v) {
    InAddr_020a9860 a;
    a.addr = v;
    return a;
}

void gpiPeerLeftCallback(u32 sock, u16 port, int a2, void *p) {
    GPIPeer *c = gpiGetPeerByAddr(p, sock, port);
    if (c != 0) {
        gsDebugFormat(1, 0, 8, data_02110e70, ((char * (*)(InAddr_020a9860))SOC_InetNtoA)(MkAddr_020a9860(sock)), port, c->profile);
        c->state = 0x6a;
    }
}

static inline InAddr_020a989c MkAddr_020a989c(u32 v) {
    InAddr_020a989c a;
    a.addr = v;
    return a;
}

void gpiPeerMessageCallback(u32 ip, u16 port, const char *data, s32 len, s32 unused, void *arg) {
    u8 **p = arg;
    Conn_020a989c *c;
    char *buf;
    char *nb;
    s32 used;
    s32 cap;
    s32 grow;
    InAddr_020a989c a;
    a = MkAddr_020a989c(ip);
    c = (Conn_020a989c *)gpiGetPeerByAddr(p, ip, port);
    if (c == 0) {
        c = (Conn_020a989c *)gpiAddPeer(p, -1, 0);
        if (c != 0) {
            c->state = 0x68;
            c->ip = ip;
            c->port = port;
        } else {
            gsDebugFormat(1, 2, 1, data_02110e98, ((const char * (*)(InAddr_020a989c))SOC_InetNtoA)(a), port);
            return;
        }
    }
    buf = c->buf;
    used = c->used;
    cap = c->cap;
    if (len > cap - used) {
        grow = 0x800;
        if (len >= 0x800)
            grow = len;
        cap = used + grow;
        nb = ((void * (*)(void *, u32))gsirealloc)(buf, cap + 1);
        if (nb == 0) {
            gsDebugFormat(1, 2, 1, data_02110ee0, ((const char * (*)(InAddr_020a989c))SOC_InetNtoA)(a), port);
            gsifree((s32)buf);
            gpiSetErrorString((u8 *)p, (s32)data_02110d8c);
            gpiCallErrorCallback(p, 1, 0);
            return;
        }
        buf = nb;
    }
    memcpy(buf + used, data, len);
    c->buf = buf;
    c->used += len;
    c->cap = cap;
    buf[c->used] = 0;
}

static inline InAddr_020a997c MkAddr_020a997c(u32 v) {
    InAddr_020a997c a;
    a.addr = v;
    return a;
}

void gpiPeerAcceptedCallback(u32 sock, u16 port, int a2, BOOL close, void *p) {
    GPIPeer *c = gpiGetPeerByAddr(p, sock, port);
    InAddr_020a997c a = MkAddr_020a997c(sock);
    if (c == 0) {
        gsDebugFormat(1, 0, 1, data_02110f2c, ((char * (*)(InAddr_020a997c))SOC_InetNtoA)(a), port);
    } else if (close) {
        c->state = 0x6a;
        gsDebugFormat(1, 0, 8, data_02110f54, ((char * (*)(InAddr_020a997c))SOC_InetNtoA)(a), port);
        return;
    }
    gsDebugFormat(1, 0, 8, data_02110f80, ((char * (*)(InAddr_020a997c))SOC_InetNtoA)(a), port);
}

void gpiPeerPingReplyCallback(void) {
}

void gpiPeerAddOp(GPIPeer *l, UnkNode_020a99f8 *n) {
    if (l == 0 || n == 0) {
        gsDebugFormat(1, 4, 2, data_02110fac);
        return;
    }
    if (l->peerOpQueue.opList == 0) {
        l->peerOpQueue.first = (GPIPeerOp *)n;
        l->peerOpQueue.last = (GPIPeerOp *)n;
        l->peerOpQueue.opList = (GPIPeerOp *)n;
    } else {
        if (l->peerOpQueue.first == l->peerOpQueue.last) {
            l->peerOpQueue.first->next = (GPIPeerOp *)n;
        } else {
            l->peerOpQueue.last->next = (GPIPeerOp *)n;
        }
        l->peerOpQueue.last = (GPIPeerOp *)n;
    }
    gsDebugFormat(1, 4, 8, data_02110fc8);
}

void gpiPeerRemoveOp(UnkList_020a9a44 *l, GTI2Socket *n) {
    GTI2Socket *p;
    GTI2Socket *q;
    if (l == 0 || n == 0) {
        gsDebugFormat(1, 4, 2, data_02110fe0);
        return;
    }
    if (l->head == 0) {
        gsDebugFormat(1, 4, 2, data_02110fe0);
        return;
    }
    p = l->first;
    if (p == l->last && p == n) {
        q = n->connections;
        l->last = q;
        l->first = q;
        l->head = q;
    } else if (p == n) {
        q = p->connections;
        l->first = q;
        l->head = q;
    } else {
        for (q = p->connections; q != n; q = q->connections) {
            if (q == 0) {
                gsDebugFormat(1, 4, 1, data_02110ffc);
                return;
            }
            p = q;
        }
        p->connections = n->connections;
    }
    gsDebugFormat(1, 4, 8, data_02111028);
    gsifree((s32)n);
}

#pragma thumb reset

