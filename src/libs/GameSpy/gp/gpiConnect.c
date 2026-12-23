#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/gsUdpEngine.h"
#include "libs/GameSpy/common/md5c.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/ghttp/ghttpProcess.h"
#include "libs/GameSpy/gp/gpi.h"
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiPeer.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/rand.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct Arg_020a69c4 Arg_020a69c4;
typedef struct Host_020a60c4 Host_020a60c4;
typedef struct Login_020a69c4 Login_020a69c4;
typedef struct Res_020a649c Res_020a649c;

struct Login_020a69c4 {
    char f0[0x80];          /* 0x00 */
    char f80[0x21];         /* 0x80 */
    char fa1[0x21];         /* 0xa1 */
    char fc2[0x242];        /* 0xc2 */
    s32 f304;               /* 0x304 */
};

struct Arg_020a69c4 {
    s32 f0;
    s32 f4;
    char f8[0x18];
};

struct Res_020a649c {
    s32 f0;
    s32 f4;
};

struct Host_020a60c4 {
    u8 pad[0xc];
    u32 **list;
};

#pragma thumb on

void randomString(char *buf, s32 n) {
    s32 i = 0;
    for (; i < n; i++)
        buf[i] = data_02110488[((u32 (*)(void))rand)() % 0x3e];
    buf[i] = 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

static inline u16 HtoNs_020a60c4(u16 v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

s32 gpiStartConnect(Conn_020a60c4 **conn, GPIOperation *op) {
    Conn_020a60c4 *o = *conn;
    u16 port;
    s32 r;
    Host_020a60c4 *h;

    strncpy(o->name, data_021104c8, 0x10);
    if (!gsUdpEngineIsInitialized()) {
        port = 6500;
        gsDebugFormat(1, 0, 8, data_021104d4);
        r = gsUdpEngineInitialize(port, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (r != 0) {
            while (r != 0 && port < 6600) {
                gsDebugFormat(1, 0, 0x10, data_021104ec, port);
                port++;
                r = gsUdpEngineInitialize(port, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (r != 0) {
                gsDebugFormat(1, 0, 1, data_02110510);
                gpiSetError((u8 *)conn, 8, (s32)data_02110544);
                gpiCallErrorCallback((u8 **)conn, 3, 1);
                return 3;
            }
        }
        if (o->f10c == 0)
            o->port = port;
    } else {
        gsDebugFormat(1, 0, 8, data_0211056c);
        o->port = gsUdpEngineGetLocalPort();
    }
    if (gsUdpEngineAddMsgHandler(o->name, o->name, 0, gpiPeerAcceptedCallback, gpiPeerLeftCallback, gpiPeerPingReplyCallback, gpiPeerMessageCallback, conn) != 0) {
        gpiSetError((u8 *)conn, 8, (s32)data_021105a4);
        gpiCallErrorCallback((u8 **)conn, 3, 1);
        return 3;
    }
    if (o->f10c != 0)
        o->port = 0;
    o->sock = ((s32 (*)(s32, s32, s32))socket)(2, 1, 0);
    if (o->sock == -1) {
        gpiSetError((u8 *)conn, 5, (s32)data_021105d0);
        gpiCallErrorCallback((u8 **)conn, 3, 1);
        return 3;
    }
    if (SetSockBlocking(o->sock, 0) == 0) {
        gpiSetError((u8 *)conn, 5, (s32)data_021105f8);
        gpiCallErrorCallback((u8 **)conn, 3, 1);
        return 3;
    }
    {
        W66SockAddrIn addr = {0};
        addr.family = 2;
        if (inet_addr(GPConnectionManagerHostname) == (u32)-1) {
            h = (Host_020a60c4 *)SOC_GetHostByName(GPConnectionManagerHostname);
            if (h == NULL) {
                gpiSetError((u8 *)conn, 5, (s32)data_0211062c);
                gpiCallErrorCallback((u8 **)conn, 3, 1);
                return 3;
            }
            addr.addr = *h->list[0];
        } else {
            addr.addr = inet_addr(GPConnectionManagerHostname);
        }
        addr.port = HtoNs_020a60c4(29900);
        if (connect(o->sock, (const W33SockAddr *)&addr, sizeof(addr)) == -1) {
            r = ((s32 (*)(s32))GOAGetLastError)(o->sock);
            if (r != -6 && r != -26 && r != -76) {
                gpiSetError((u8 *)conn, 5, (s32)data_02110660);
                gpiCallErrorCallback((u8 **)conn, 3, 1);
                return 3;
            }
        }
    }
    op->state = 1;
    o->state = 1;
    return 0;
}

int gpiConnect(u8 **p, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5,
                  const char *s6, const char *s7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12) {
    u8 *o;
    u8 *req;
    GPIOperation *node;
    int r;
    o = *p;
    if (*(s32 *)(o + 0x1f4) == 4) {
        r = gpiReset((UnkStruct_020a3a3c **)p);
        if (r != 0)
            return r;
    }
    if (*(s32 *)(o + 0x1f4) != 0) {
        gpiSetErrorString((u8 *)p, (s32)data_02110688);
        return 2;
    }
    *(s32 *)(o + 0x10c) = 1;
    strzcpy((s32)(o + 0x110), (s32)s1, 0x1f);
    strzcpy((s32)(o + 0x12f), (s32)s2, 0x15);
    strzcpy((s32)(o + 0x144), (s32)s3, 0x33);
    strzcpy((s32)(o + 0x177), (s32)s4, 0x1f);
    _strlwr((char *)(o + 0x144));
    req = ((void * (*)(u32))gsimalloc)(0x308);
    if (req == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_0211069c);
        return 1;
    }
    ((void (*)(void *, s32, u32))memset)(req, 0, 0x308);
    *(s32 *)(req + 0x304) = a9;
    if (s5[0] != 0 && s6[0] != 0) {
        strzcpy((s32)(req + 0xc2), (s32)s5, 0x100);
        strzcpy((s32)(req + 0x1c2), (s32)s6, 0x100);
    }
    if (s7 != 0)
        strzcpy((s32)(req + 0x2c2), (s32)s7, 0x41);
    r = gpiAddOperation(p, 0, (u32)req, &node, a10, a11, a12);
    if (r != 0)
        return r;
    r = gpiStartConnect((Conn_020a60c4 **)p, node);
    if (r != 0) {
        node->result = r;
        gpiFailedOpCallback((Conn_020a8938 **)p, node);
        gpiDisconnect(p, 0);
        return r;
    }
    if (node->blocking != 0) {
        r = gpiProcess(p, node->id);
        if (r != 0)
            return r;
    }
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

/* connection object: *(W97Conn **)conn */

#pragma thumb on

s32 gpiSendLogin(Conn_020a649c **conn, Login_020a649c *l) {
    char buf[0x200];
    char user[0x52];
    char resp[0x21];
    char partner[0xb];
    Res_020a649c *res;
    Conn_020a649c *o = *conn;
    char *s;

    randomString(l->f80, 0x20);
    if (l->f1c2[0] != '\0')
        s = l->f1c2;
    else
        s = o->pass;
    MD5Digest(s, strlen(s), l->fa1);
    if (o->f1a4 != 0)
        OS_SPrintf(partner, data_021106ac, o->f1a4);
    else
        __memcpy(partner, data_021106b0, 1);
    if (l->fc2[0] != '\0') {
        s = l->fc2;
    } else {
        if (o->uniq[0] != '\0') {
            OS_SPrintf(user, data_021106b4, partner, o->uniq);
            s = user;
        } else {
            OS_SPrintf(user, data_021106bc, partner, o->nick, o->email);
            s = user;
        }
    }
    OS_SPrintf(buf, data_021106c4, l->fa1, data_021106d4, s, l->f80, l->f0, l->fa1);
    MD5Digest(buf, strlen(buf), resp);
    if (o->f100 != 0) {
        gpiFindProfileByUser((W36Obj *)conn, (s32)o->nick, (s32)o->email, (void **)&res);
        if (res != NULL) {
            o->f19c = res->f4;
            o->f1a0 = res->f0;
        }
    }
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110708);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110710);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, l->f80);
    if (l->fc2[0] != '\0') {
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_0211071c);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, l->fc2);
    } else if (o->uniq[0] != '\0') {
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110728);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, o->uniq);
    } else {
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110738);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, o->nick);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110740);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, o->email);
    }
    if (o->f19c != 0) {
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110744);
        gpiAppendIntToBuffer(conn, &o->out, o->f19c);
    }
    if (o->f1a0 != 0) {
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110750);
        gpiAppendIntToBuffer(conn, &o->out, o->f1a0);
    }
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_0211075c);
    gpiAppendIntToBuffer(conn, &o->out, o->f1a4);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110768);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, resp);
    if (o->f10c == 1)
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110774);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110780);
    gpiAppendIntToBuffer(conn, &o->out, o->port);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110788);
    gpiAppendIntToBuffer(conn, &o->out, o->f608);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110794);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, __GSIACGamename);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107a0);
    gpiAppendIntToBuffer(conn, &o->out, o->f60c);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107b0);
    gpiAppendIntToBuffer(conn, &o->out, 3);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107c0);
    gpiAppendIntToBuffer(conn, &o->out, o->f62c);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107c8);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107d0);
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

/* connection object: *(W97Conn **)conn */

#pragma thumb on

s32 gpiSendNewuser(Conn_020a67e4 **conn, Req_020a67e4 *r) {
    char tmp[0x41];
    char enc[0x5a];
    char pass[0x2d];
    Conn_020a67e4 *o = *conn;
    u32 len;
    u32 i;

    gpiEncodeString(o->pass, pass);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107d8);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107e4);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, o->email);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107ec);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, o->nick);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107f4);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, pass);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110788);
    gpiAppendIntToBuffer(conn, &o->out, o->f608);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110794);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, __GSIACGamename);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107a0);
    gpiAppendIntToBuffer(conn, &o->out, o->f60c);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110728);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, o->uniq);
    if (r->f2c2[0] != '\0') {
        len = strlen(r->f2c2);
        Util_RandSeed(0x79707367);
        for (i = 0; i < len; i++)
            tmp[i] = r->f2c2[i] ^ (char)Util_RandInt(0, 0xff);
        tmp[i] = 0;
        B64Encode(tmp, enc, len, 1);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_02110804);
        ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, enc);
    }
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_0211075c);
    gpiAppendIntToBuffer(conn, &o->out, o->f1a4);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107c8);
    ((s32 (*)(void *, GPIBuffer *, const char *))gpiAppendStringToBuffer)(conn, &o->out, data_021107d0);
    return 0;
}

#define PARSE_ERR(msg)                          \
    do {                                        \
        ((void (*)(Conn_020a69c4 **, s32, const char *))gpiSetError)(conn, 1, msg);            \
        ((void (*)(Conn_020a69c4 **, s32, s32))gpiCallErrorCallback)(conn, 3, 1);              \
        return 3;                               \
    } while (0)

s32 gpiProcessConnect(Conn_020a69c4 **conn, GPIOperation *op, char *input) {
    char buf[0x200];
    char user[0x52];
    char resp[0x21];
    char uniq[0x15];
    char partner[0xb];
    GPICallback cb;
    Arg_020a69c4 *arg;
    char *s;
    Login_020a69c4 *l;
    s32 r;
    Conn_020a69c4 *o = *conn;

    if (gpiCheckForError((u8 **)conn, input, 0)) {
        s32 code = o->f5b8;
        if (code == 0x106 && o->f1a0 != 0) {
            gpiRemoveProfileByID((W36Obj *)conn, o->f1a0);
            o->f19c = 0;
            o->f1a0 = 0;
        } else if (code == 0x201 && ((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110810, buf, 0x200)) {
            o->f1a0 = ((s32 (*)(const char *))atoi)(buf);
        }
        ((void (*)(Conn_020a69c4 **, s32, const char *))gpiSetError)(conn, o->f5b8, o->err);
        ((void (*)(Conn_020a69c4 **, s32, s32))gpiCallErrorCallback)(conn, 4, 1);
        return 4;
    }

    l = op->data;
    switch (op->state) {
    case 1:
        if (((s32 (*)(const char *, const char *, u32))strncmp)(input, data_02110818, 5))
            PARSE_ERR(data_02110820);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110710, l->f0, 0x80))
            PARSE_ERR(data_02110820);
        if (l->f304 != 0) {
            r = gpiSendNewuser((Conn_020a67e4 **)conn, (Req_020a67e4 *)l);
            if (r != 0)
                return r;
            op->state = 3;
        } else {
            r = gpiSendLogin((Conn_020a649c **)conn, (Login_020a649c *)l);
            if (r != 0)
                return r;
            op->state = 2;
        }
        break;
    case 3:
        if (((s32 (*)(const char *, const char *, u32))strncmp)(input, data_02110850, 5))
            PARSE_ERR(data_02110820);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110744, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f19c = ((s32 (*)(const char *))atoi)(buf);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110750, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f1a0 = ((s32 (*)(const char *))atoi)(buf);
        r = gpiSendLogin((Conn_020a649c **)conn, (Login_020a649c *)l);
        if (r != 0)
            return r;
        op->state = 2;
        break;
    case 2:
        if (((s32 (*)(const char *, const char *, u32))strncmp)(input, data_02110888, 5))
            PARSE_ERR(data_02110820);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110890, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f198 = ((s32 (*)(const char *))atoi)(buf);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110744, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f19c = ((s32 (*)(const char *))atoi)(buf);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110750, buf, 0x200))
            PARSE_ERR(data_02110858);
        o->f1a0 = ((s32 (*)(const char *))atoi)(buf);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_02110728, uniq, 0x15))
            uniq[0] = '\0';
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_0211089c, o->f610, 0x19))
            o->f610[0] = '\0';
        if (o->f1a4 != 0)
            OS_SPrintf(partner, data_021106ac, o->f1a4);
        else
            __memcpy(partner, data_021106b0, 1);
        if (l->fc2[0] != '\0') {
            s = l->fc2;
        } else if (o->uniq[0] != '\0') {
            OS_SPrintf(user, data_021106b4, partner, o->uniq);
            s = user;
        } else {
            OS_SPrintf(user, data_021106bc, partner, o->nick, o->email);
            s = user;
        }
        OS_SPrintf(buf, data_021106c4, l->fa1, data_021106d4, s, l->f0, l->f80, l->fa1);
        MD5Digest(buf, strlen(buf), resp);
        if (!((BOOL (*)(char *, const char *, char *, s32))gpiValueForKey)(input, data_021108a4, buf, 0x200))
            PARSE_ERR(data_02110858);
        if (((s32 (*)(const void *, const void *, u32))memcmp)(resp, buf, 0x20)) {
            ((void (*)(Conn_020a69c4 **, s32, const char *))gpiSetError)(conn, 0x108, data_021108ac);
            ((void (*)(Conn_020a69c4 **, s32, s32))gpiCallErrorCallback)(conn, 3, 1);
            return 3;
        }
        if (o->f100 != 0) {
            GPIProfile *res = gpiProfileListAdd((W36Obj *)conn, o->f1a0);
            res->profileId = o->f1a0;
            res->userId = o->f19c;
        }
        o->f1f4 = 3;
        cb = op->callback;
        if (cb.callback != NULL) {
            arg = (Arg_020a69c4 *)((void * (*)(u32))gsimalloc)(sizeof(Arg_020a69c4));
            if (arg == NULL) {
                ((void (*)(Conn_020a69c4 **, const char *))gpiSetErrorString)(conn, data_0211069c);
                return 1;
            }
            ((void (*)(void *, s32, u32))memset)(arg, 0, 0x20);
            arg->f4 = o->f1a0;
            arg->f0 = 0;
            ((void (*)(char *, const char *, u32))strzcpy)(arg->f8, uniq, 0x15);
            r = gpiAddCallback((u8 **)conn, cb, arg, (u8 *)op, 0);
            if (r != 0)
                return r;
        }
        gpiRemoveOperation((u8 **)conn, op);
        break;
    }
    return 0;
}

int gpiCheckConnect(u8 **p) {
    u8 *o = *p;
    s32 st;
    int r = gpiCheckSocketConnect(p, *(u32 *)(o + 0x1f0), &st);
    if (r != 0)
        return r;
    if (st == 4) {
        gpiSetError((u8 *)p, 0x107, (s32)data_021108cc);
        gpiCallErrorCallback(p, 4, 1);
        return 4;
    }
    if (st == 0)
        return 0;
    *(u32 *)(o + 0x1f4) = 2;
    return 0;
}

BOOL gpiDisconnectCleanupProfile(u8 **p, GPIProfile *it) {
    u8 *o = *p;
    if (it->buddyStatus != 0 && *(s32 *)(o + 0x104) == 0) {
        gsifree((s32)it->buddyStatus->statusString);
        it->buddyStatus->statusString = 0;
        gsifree((s32)it->buddyStatus->locationString);
        it->buddyStatus->locationString = 0;
        gsifree((s32)it->buddyStatus);
        it->buddyStatus = 0;
    }
    if (it->buddyStatusInfo != 0 && *(s32 *)(o + 0x104) == 0) {
        gsifree((s32)it->buddyStatusInfo->richStatus);
        it->buddyStatusInfo->richStatus = 0;
        gsifree((s32)it->buddyStatusInfo->gameType);
        it->buddyStatusInfo->gameType = 0;
        gsifree((s32)it->buddyStatusInfo->gameVariant);
        it->buddyStatusInfo->gameVariant = 0;
        gsifree((s32)it->buddyStatusInfo->gameMapName);
        it->buddyStatusInfo->gameMapName = 0;
        if (it->buddyStatusInfo->extendedInfoKeys != 0) {
            ArrayFree(it->buddyStatusInfo->extendedInfoKeys);
            it->buddyStatusInfo->extendedInfoKeys = 0;
        }
        gsifree((s32)it->buddyStatusInfo);
        it->buddyStatusInfo = 0;
    }
    gsifree((s32)it->authSig);
    it->authSig = 0;
    gsifree((s32)it->peerSig);
    it->peerSig = 0;
    it->requestCount = 0;
    if (it->cache == 0 || (*(s32 *)(o + 0x104) == 1 && it->buddyStatus == 0 && it->buddyStatusInfo == 0)) {
        gpiRemoveProfile((u8 *)p, (s32)it);
        return FALSE;
    }
    return TRUE;
}

void gpiDisconnect(u8 **p, BOOL quit) {
    s32 tmp;
    u8 *o;
    s32 st;
    GPIPeer *n;
    GPIPeer *cur;
    o = *p;
    st = *(s32 *)(o + 0x1f4);
    if (st == 4)
        return;
    if (st != 0) {
        if (quit && st == 3) {
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(p, o + 0x210, data_021108f4);
            gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(p, o + 0x210, data_021107d0);
        }
        gpiSendFromBuffer(p, (void *)*(s32 *)(o + 0x1f0), (GPIBuffer *)(o + 0x210), &tmp, 1, data_02110908);
        if (*(s32 *)(o + 0x1f0) != -1) {
            ((s32 (*)(s32, s32))shutdown)(*(s32 *)(o + 0x1f0), 2);
            ((s32 (*)(s32))closesocket)(*(s32 *)(o + 0x1f0));
            *(s32 *)(o + 0x1f0) = -1;
        }
        *(s32 *)(o + 0x1f4) = 4;
        *(s32 *)(o + 0x19c) = 0;
        *(s32 *)(o + 0x1a0) = 0;
    }
    if (gsUdpEngineIsInitialized()) {
        gsUdpEngineRemoveMsgHandler(o + 0x220);
        if (gsUdpEngineNoMoreMsgHandlers() && gsUdpEngineNoApp())
            gsUdpEngineShutdown();
    }
    gsifree((s32)*(void **)(o + 0x1f8));
    *(void **)(o + 0x1f8) = 0;
    gsifree((s32)*(void **)(o + 0x208));
    *(void **)(o + 0x208) = 0;
    gsifree((s32)*(void **)(o + 0x210));
    *(void **)(o + 0x210) = 0;
    gsifree((s32)*(void **)(o + 0x5e0));
    *(void **)(o + 0x5e0) = 0;
    gsifree((s32)*(void **)(o + 0x5f0));
    *(void **)(o + 0x5f0) = 0;
    while (*(void **)(o + 0x5c4) != 0)
        gpiRemoveOperation(p, *(void **)(o + 0x5c4));
    *(void **)(o + 0x5c4) = 0;
    n = *(GPIPeer **)(o + 0x5d4);
    while (n != 0) {
        cur = n;
        n = n->pnext;
        gpiDestroyPeer((s32)p, (u8 *)cur);
    }
    *(void **)(o + 0x5d4) = 0;
    while (!gpiProfileMap((W36Obj *)p, gpiDisconnectCleanupProfile, 0))
        ;
}

#pragma thumb reset

