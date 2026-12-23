#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiBuddy.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiKeys.h"
#include "libs/GameSpy/gp/gpiPeer.h"
#include "libs/GameSpy/gp/gpiProfile.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"

typedef struct Arg_020a4abc Arg_020a4abc;
typedef struct Arg_020a5268 Arg_020a5268;
typedef struct Conn_020a40c0 Conn_020a40c0;
typedef struct Conn_020a4abc Conn_020a4abc;
typedef struct DateArg_020a40c0 DateArg_020a40c0;
typedef struct MsgArg_020a40c0 MsgArg_020a40c0;
typedef struct Op_020a5268 Op_020a5268;
typedef struct Prof_020a40c0 Prof_020a40c0;
typedef struct Prof_020a4abc Prof_020a4abc;
typedef struct ReqArg_020a40c0 ReqArg_020a40c0;
typedef struct StatusArg_020a40c0 StatusArg_020a40c0;

struct Op_020a5268 {
    u8 pad0[4];
    void *param;                    /* 0x04 */
    void *cb;                       /* 0x08 */
    struct Op_020a5268 *next;       /* 0x0c */
    s32 type;                       /* 0x10 */
};

struct Arg_020a5268 {
    u32 id;
    char **keys;
    char **vals;
    s32 count;
};

struct Prof_020a40c0 {
    s32 id;
    u8 pad4[4];
    GPIBuddyStatus *status;    /* 0x08 */
    s32 *info;                  /* 0x0c */
    u8 pad10[4];
    char *sig;                  /* 0x14 */
    s32 requests;               /* 0x18 */
};

struct MsgArg_020a40c0 {
    s32 id;
    s32 date;
    char *msg;
};

struct ReqArg_020a40c0 {
    s32 id;
    s32 date;
    char reason[0x404];
};

struct DateArg_020a40c0 {
    s32 id;
    s32 date;
};

struct StatusArg_020a40c0 {
    s32 id;
    s32 date;
    s32 index;
};

struct Conn_020a40c0 {
    u8 pad0[0x1b0];
    GPICallback cbRequest;  /* 0x1b0 */
    GPICallback cbStatus;   /* 0x1b8 */
    GPICallback cbMessage;  /* 0x1c0 */
    GPICallback cbUtm;      /* 0x1c8 */
    GPICallback cbInvite;   /* 0x1d0 */
    u8 pad1d8[8];
    GPICallback cbAuth;     /* 0x1e0 */
    GPICallback cbRevoke;   /* 0x1e8 */
    u8 pad1f0[0x5d0 - 0x1f0];
    s32 nextIndex;          /* 0x5d0 */
};

struct Prof_020a4abc {
    u8 pad0[8];
    s32 *f8;
    GPIBuddyStatusInfo *fc;
};

struct Arg_020a4abc {
    s32 f0;
    s32 f4;
    s32 f8;
};

struct Conn_020a4abc {
    u8 pad0[0x1b8];
    GPICallback cb;
    u8 pad1c0[0x5d0 - 0x1c0];
    s32 f5d0;
};

#pragma thumb on

int gpiSendAuthBuddyRequest(u8 **p, GPIProfile *info) {
    u8 *o = *p;
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110160);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0211016c);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110178);
    gpiAppendIntToBuffer(p, o + 0x210, info->profileId);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110188);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)info->authSig);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110190);
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

#define SWAP32(x) ((((u32)(x) >> 24) & 0xff) | (((u32)(x) >> 8) & 0x0000ff00) | (((u32)(x) << 8) & 0x00ff0000) | (((u32)(x) << 24) & 0xff000000))

static inline u16 Swap16(u16 x) {
    return (u16)(((x >> 8) & 0xff) | ((x << 8) & 0xff00));
}

#define FAIL() \
    { \
        ((void (*)(W97Conn_gpiProcessRecvBuddyMessage **, s32, const char *))gpiSetError)(conn, 1, data_021101a0); \
        ((void (*)(W97Conn_gpiProcessRecvBuddyMessage **, s32, s32))gpiCallErrorCallback)(conn, 3, 1); \
        return 3; \
    }

#define NOMEM() \
    { \
        ((void (*)(W97Conn_gpiProcessRecvBuddyMessage **, const char *))gpiSetErrorString)(conn, data_021101dc); \
        return 1; \
    }

s32 gpiProcessRecvBuddyMessage(W97Conn_gpiProcessRecvBuddyMessage **conn, char *in) {
    char buf[0x1000];
    char str[0x100];
    char num[0x10];
    GPICallback message;
    GPICallback invite;
    GPICallback status;
    GPICallback revoke;
    GPICallback auth;
    GPICallback request;
    GPICallback utm;
    Conn_020a40c0 *c = (Conn_020a40c0 *)*conn;
    s32 type;
    s32 id;
    s32 date;
    s32 product;
    Prof_020a40c0 *prof;
    char *p;
    s32 r;

    if (!gpiValueForKey(in, data_02110198, buf, sizeof(buf)))
        FAIL();
    type = ((s32 (*)(const char *))atoi)(buf);
    if (!gpiValueForKey(in, data_021101d0, buf, sizeof(buf)))
        FAIL();
    id = ((s32 (*)(const char *))atoi)(buf);
    if (gpiValueForKey(in, data_021101d4, buf, sizeof(buf)))
        date = ((s32 (*)(const char *))atoi)(buf);
    else
        date = gsiTimeInSec(0);

    switch (type) {
    case 1: {
        message = c->cbMessage;
        if (message.callback != NULL) {
            MsgArg_020a40c0 *arg = ((void * (*)(u32))gsimalloc)(sizeof(MsgArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
                FAIL();
            arg->msg = ((void * (*)(u32))gsimalloc)(strlen(buf) + 1);
            if (arg->msg == NULL)
                NOMEM();
            strcpy(arg->msg, buf);
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback((u8 **)conn, message, arg, NULL, 2);
            if (r != 0)
                return r;
        }
        break;
    }
    case 5: {
        utm = c->cbUtm;
        if (utm.callback != NULL) {
            MsgArg_020a40c0 *arg = ((void * (*)(u32))gsimalloc)(sizeof(MsgArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
                FAIL();
            arg->msg = ((void * (*)(u32))gsimalloc)(strlen(buf) + 1);
            if (arg->msg == NULL)
                NOMEM();
            strcpy(arg->msg, buf);
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback((u8 **)conn, utm, arg, NULL, 11);
            if (r != 0)
                return r;
        }
        break;
    }
    case 2: {
        prof = gpiProfileListAdd((W36Obj *)conn, id);
        if (prof == NULL)
            NOMEM();
        if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
            FAIL();
        p = strstr(buf, data_021101f4);
        if (p == NULL)
            FAIL();
        *p = 0;
        if (strlen(p + 8) != 0x20)
            FAIL();
        gsifree((s32)prof->sig);
        prof->sig = NULL;
        prof->sig = (char *)goastrdup((s32)(p + 8));
        prof->requests++;
        request = c->cbRequest;
        if (request.callback != NULL) {
            ReqArg_020a40c0 *arg = ((void * (*)(u32))gsimalloc)(sizeof(ReqArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            ((void (*)(char *, const char *, int))strzcpy)(arg->reason, buf, 0x401);
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback((u8 **)conn, request, arg, NULL, 6);
            if (r != 0)
                return r;
        }
        break;
    }
    case 4: {
        auth = c->cbAuth;
        if (auth.callback != NULL) {
            DateArg_020a40c0 *arg = ((void * (*)(u32))gsimalloc)(sizeof(DateArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback((u8 **)conn, auth, arg, NULL, 10);
            if (r != 0)
                return r;
        }
        break;
    }
    case 6: {
        revoke = c->cbRevoke;
        if (revoke.callback != NULL) {
            DateArg_020a40c0 *arg = ((void * (*)(u32))gsimalloc)(sizeof(DateArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback((u8 **)conn, revoke, arg, NULL, 12);
            if (r != 0)
                return r;
        }
        break;
    }
    case 100: {
        GPIBuddyStatus *st;
        prof = gpiProfileListAdd((W36Obj *)conn, id);
        if (prof == NULL)
            NOMEM();
        if (prof->status == NULL) {
            prof->status = ((void * (*)(u32))gsimalloc)(sizeof(GPIBuddyStatus));
            if (prof->status == NULL)
                NOMEM();
            __builtin__clear(prof->status, sizeof(GPIBuddyStatus));
            if (prof->info != NULL) {
                prof->status->buddyIndex = *prof->info;
                gpiRemoveBuddyStatusInfo((u8 *)prof->info);
                prof->info = NULL;
            } else {
                prof->status->buddyIndex = c->nextIndex++;
            }
        }
        st = prof->status;
        if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
            FAIL();
        if (!gpiValueForKey(buf, data_02110200, num, sizeof(num)))
            FAIL();
        st->status = ((s32 (*)(const char *))atoi)(num);
        gsifree((s32)st->statusString);
        st->statusString = NULL;
        if (!gpiValueForKey(buf, data_02110204, str, sizeof(str)))
            str[0] = 0;
        st->statusString = (char *)goastrdup((s32)str);
        if (st->statusString == NULL)
            NOMEM();
        gsifree((s32)st->locationString);
        st->locationString = NULL;
        if (!gpiValueForKey(buf, data_0211020c, str, sizeof(str)))
            str[0] = 0;
        st->locationString = (char *)goastrdup((s32)str);
        if (st->locationString == NULL)
            NOMEM();
        if (!gpiValueForKey(buf, data_02110214, num, sizeof(num)))
            st->ip = 0;
        else
            st->ip = SWAP32(((s32 (*)(const char *))atoi)(num));
        if (!gpiValueForKey(buf, data_0211021c, num, sizeof(num)))
            st->port = 0;
        else
            st->port = Swap16(((s32 (*)(const char *))atoi)(num));
        if (!gpiValueForKey(buf, data_02110220, num, sizeof(num)))
            st->quietModeFlags = 0;
        else
            st->quietModeFlags = ((s32 (*)(const char *))atoi)(num);
        status = c->cbStatus;
        if (status.callback != NULL) {
            StatusArg_020a40c0 *arg = ((void * (*)(u32))gsimalloc)(sizeof(StatusArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->index = st->buddyIndex;
            arg->date = date;
            r = gpiAddCallback((u8 **)conn, status, arg, NULL, 5);
            if (r != 0)
                return r;
        }
        break;
    }
    case 101: {
        if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
            FAIL();
        p = strstr(buf, data_0211021c);
        if (p == NULL)
            FAIL();
        if (p[3] == 0)
            FAIL();
        product = ((s32 (*)(const char *))atoi)(p + 3);
        p = strstr(buf, data_02110228);
        if (p != NULL)
            ((void (*)(char *, const char *, int))strzcpy)(str, p + 3, sizeof(str));
        else
            str[0] = 0;
        invite = c->cbInvite;
        if (invite.callback != NULL) {
            GPRecvGameInviteArg *arg = ((void * (*)(u32))gsimalloc)(sizeof(GPRecvGameInviteArg));
            if (arg == NULL)
                NOMEM();
            arg->profile = id;
            arg->productID = product;
            strcpy(arg->location, str);
            r = gpiAddCallback((u8 **)conn, invite, arg, NULL, 0);
            if (r != 0)
                return r;
        }
        break;
    }
    case 102:
        if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
            FAIL();
        gpiSendBuddyMessage((u8 **)conn, id, 0x67, (u32)data_0211022c, 0, 0);
        break;
    }
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

#define GETKEY(k) \
    if (!gpiValueForKey(cmd, k, buf, 0x400)) { \
        ((void (*)(W97Conn_gpiProcessRecvBuddyStatusInfo **, s32, const char *))gpiSetError)(conn, 1, data_021101a0); \
        ((void (*)(W97Conn_gpiProcessRecvBuddyStatusInfo **, s32, s32))gpiCallErrorCallback)(conn, 3, 1); \
        return 3; \
    }

s32 gpiProcessRecvBuddyStatusInfo(W97Conn_gpiProcessRecvBuddyStatusInfo **conn, const char *cmd) {
    char buf[0x400];
    GPICallback cb;
    s32 pid;
    s32 now;
    Conn_020a4abc *c;
    Prof_020a4abc *prof;
    GPIBuddyStatusInfo *st;
    Arg_020a4abc *arg;
    s32 r;

    c = (Conn_020a4abc *)*conn;
    now = gsiTimeInSec(0);
    GETKEY(data_02110230);
    pid = ((s32 (*)(const char *))atoi)(buf);
    prof = gpiProfileListAdd((W36Obj *)conn, pid);
    if (prof == NULL) {
        gpiSetErrorString((u8 *)conn, (s32)data_021101dc);
        return 1;
    }
    st = prof->fc;
    if (st == NULL) {
        prof->fc = ((void * (*)(u32))gsimalloc)(sizeof(GPIBuddyStatusInfo));
        if (prof->fc == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_021101dc);
            return 1;
        }
        ((void (*)(void *, s32, u32))memset)(prof->fc, 0, sizeof(GPIBuddyStatusInfo));
        if (prof->f8 != NULL) {
            prof->fc->buddyIndex = *prof->f8;
            gpiRemoveBuddyStatus((u8 *)prof->f8);
            prof->f8 = NULL;
        } else {
            prof->fc->buddyIndex = c->f5d0++;
        }
        prof->fc->extendedInfoKeys = ArrayNew(8, 1, ((void (*)(void *))gpiStatusInfoKeyFree));
        st = prof->fc;
        if (st->extendedInfoKeys == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_021101dc);
            return 1;
        }
    }
    GETKEY(data_0211023c);
    st->statusState = ((s32 (*)(const char *))atoi)(buf);
    GETKEY(data_02110244);
    st->buddyIp = SWAP32(((s32 (*)(const char *))atoi)(buf));
    GETKEY(data_0211024c);
    st->buddyPort = ((s32 (*)(const char *))atoi)(buf);
    GETKEY(data_02110254);
    st->hostIp = SWAP32(((s32 (*)(const char *))atoi)(buf));
    GETKEY(data_02110260);
    st->hostPrivateIp = SWAP32(((s32 (*)(const char *))atoi)(buf));
    GETKEY(data_0211026c);
    st->queryPort = ((s32 (*)(const char *))atoi)(buf);
    GETKEY(data_02110274);
    st->hostPort = ((s32 (*)(const char *))atoi)(buf);
    GETKEY(data_0211027c);
    st->sessionFlags = ((s32 (*)(const char *))atoi)(buf);
    gsifree((s32)st->richStatus);
    st->richStatus = NULL;
    GETKEY(data_02110288);
    st->richStatus = (char *)goastrdup((s32)buf);
    gsifree((s32)st->gameType);
    st->gameType = NULL;
    GETKEY(data_02110294);
    st->gameType = (char *)goastrdup((s32)buf);
    gsifree((s32)st->gameVariant);
    st->gameVariant = NULL;
    GETKEY(data_021102a0);
    st->gameVariant = (char *)goastrdup((s32)buf);
    gsifree((s32)st->gameMapName);
    st->gameMapName = NULL;
    GETKEY(data_021102ac);
    st->gameMapName = (char *)goastrdup((s32)buf);
    GETKEY(data_021102b8);
    st->productId = ((s32 (*)(const char *))atoi)(buf);
    GETKEY(data_021102c4);
    st->quietModeFlags = ((s32 (*)(const char *))atoi)(buf);

    cb = c->cb;
    if (cb.callback != NULL) {
        arg = ((void * (*)(u32))gsimalloc)(sizeof(Arg_020a4abc));
        if (arg == NULL) {
            gpiSetErrorString((u8 *)conn, (s32)data_021101dc);
            return 1;
        }
        arg->f4 = now;
        arg->f8 = st->buddyIndex;
        arg->f0 = pid;
        r = gpiAddCallback((u8 **)conn, cb, arg, NULL, 0);
        if (r != 0)
            return r;
    }
    return 0;
}

int gpiSendServerBuddyMessage(u8 **p, u32 a1, u32 a2, const char *a3) {
    u8 *o = *p;
    char buf[0xdad];
    strzcpy((s32)buf, (s32)a3, 0xdad);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110198);
    gpiAppendIntToBuffer(p, o + 0x210, a2);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0211016c);
    gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_021102d4);
    gpiAppendIntToBuffer(p, o + 0x210, a1);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_021101ec);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)buf);
    gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110190);
    return 0;
}

int gpiSendBuddyMessage(u8 **p, u32 a1, s32 a2, u32 a3, s32 a4, s32 a5) {
    GPIProfile *it;
    GPIPeer *c;
    int r;
    c = gpiGetPeerByProfile(p, a1);
    if (c == 0) {
        if (!gpiGetProfile((W36Obj *)p, a1, (void **)&it) || it->buddyStatusInfo == 0 || it->buddyStatusInfo->buddyPort == 0) {
            if (a4 == 0xb00)
                return 3;
            return gpiSendServerBuddyMessage(p, a1, a2, (const char *)a3);
        }
        c = gpiAddPeer(p, a1, 1);
        if (c == 0)
            return 1;
        if (it->peerSig == 0) {
            r = gpiPeerGetSig(p, c);
            if (r != 0)
                return r;
        } else {
            r = gpiPeerStartConnect(p, c);
            if (r != 0)
                return r;
        }
    } else if (c->state == 0x6a && gpiGetProfile((W36Obj *)p, a1, (void **)&it)) {
        if (it->buddyStatusInfo != 0)
            it->buddyStatusInfo->buddyPort = 0;
        if (a4 == 0xb00)
            return 3;
        if (a2 < 100)
            return gpiSendServerBuddyMessage(p, a1, a2, (const char *)a3);
    }
    if (a5 != 0)
        gpiPeerAddOp(c, (UnkNode_020a99f8 *)a5);
    r = gpiPeerAddMessage(p, c, a2, (const char *)a3);
    if (r != 0)
        return r;
    return 0;
}

int gpiBuddyHandleKeyRequest(void *p, GPIPeer *a1) {
    char *s;
    int r;
    r = gpiSaveKeysToBuffer(p, &s);
    if (r != 0)
        return r;
    if (s == 0)
        s = data_021102d8;
    r = gpiSendBuddyMessage(p, a1->profile, 0x69, (u32)s, 0xb00, 0);
    if (r != 0)
        return r;
    {
        char *t = s;
        if (strcmp(t, data_021102d8) != 0)
            gsifree((s32)t);
    }
    return 0;
}

#pragma thumb reset

/* growable text buffer used by the presence connection (0x020a3xxx-0x020a8xxx) */

#pragma thumb on

s32 gpiBuddyHandleKeyReply(W97Conn_gpiBuddyHandleKeyReply **conn, GPIPeer *peer, char *data) {
    char key[0x200];
    char val[0x200];
    char dkey[0x200];
    char dval[0x200];
    GPIProfile *prof;
    GPICallback cb1;
    s32 len;
    s32 pos;
    s32 found;
    GPICallback cb2;
    GPICallback cb3;
    s32 count;
    char **keys;
    char **vals;
    Op_020a5268 *op;
    Arg_020a5268 *arg;
    s32 i;

    if (!gpiGetProfile((W36Obj *)conn, peer->profile, (void **)&prof)) {
        gpiSetErrorString((u8 *)conn, (s32)data_021102dc);
        return 2;
    }
    if (((s32 (*)(const char *, const char *))strcmp)(data, data_021102d8) == 0) {
        for (op = (Op_020a5268 *)peer->peerOpQueue.first; op != NULL; op = op->next) {
            if (op->type == 0x68)
                break;
        }
        if (op == NULL)
            return 0;
        if (op->type == 0x68 && op->cb != NULL) {
            arg = ((void * (*)(u32))gsimalloc)(0x10);
            cb1.callback = op->cb;
            cb1.param = op->param;
            arg->keys = NULL;
            arg->count = 0;
            arg->vals = NULL;
            arg->id = peer->profile;
            gpiAddCallback((u8 **)conn, cb1, arg, NULL, 0);
            gpiPeerRemoveOp((UnkList_020a9a44 *)peer, (GTI2Socket *)op);
        }
    } else {
        i = 0;
        len = 0;
        pos = 0;
        found = 0;
        gpiReadKeyAndValue((u8 **)conn, data, &pos, key, val);
        if (((s32 (*)(const char *, const char *))strcmp)(key, data_021102f0) != 0) {
            gpiSetError((u8 *)conn, 1, (s32)data_021102f8);
            gpiCallErrorCallback((u8 **)conn, 3, 0);
            return 3;
        }
        count = ((s32 (*)(const char *))atoi)(val);
        if (count == 0) {
            for (op = (Op_020a5268 *)peer->peerOpQueue.first; op != NULL; op = op->next) {
                if (op->type == 0x68)
                    break;
            }
            if (op == NULL)
                return 0;
            if (op->type == 0x68 && op->cb != NULL) {
                arg = ((void * (*)(u32))gsimalloc)(0x10);
                cb2.callback = op->cb;
                cb2.param = op->param;
                arg->keys = NULL;
                arg->count = 0;
                arg->vals = NULL;
                arg->id = peer->profile;
                gpiAddCallback((u8 **)conn, cb2, arg, NULL, 0);
                gpiPeerRemoveOp((UnkList_020a9a44 *)peer, (GTI2Socket *)op);
            }
        } else {
            keys = ((void * (*)(u32))gsimalloc)(count * 4);
            vals = ((void * (*)(u32))gsimalloc)(count * 4);
            for (i = 0; i < count; i++) {
                gpiReadKeyAndValue((u8 **)conn, data, &pos, key, val);
                B64Decode(key, dkey, strlen(key), &len, 2);
                dkey[len] = 0;
                B64Decode(val, dval, strlen(val), &len, 2);
                dval[len] = 0;
                keys[i] = ((char * (*)(const char *))goastrdup)(dkey);
                vals[i] = ((char * (*)(const char *))goastrdup)(dval);
                if (gpiStatusInfoCheckKey(conn, prof->buddyStatusInfo->extendedInfoKeys, dkey, (char **)&found) == 0 && found == 0)
                    gpiStatusInfoAddKey(conn, prof->buddyStatusInfo->extendedInfoKeys, dkey, dval);
                else
                    ((void (*)(W97Conn_gpiBuddyHandleKeyReply **, void *, const char *, const char *))gpiStatusInfoSetKey)(conn, prof->buddyStatusInfo->extendedInfoKeys, dkey, dval);
            }
            for (op = (Op_020a5268 *)peer->peerOpQueue.first; op != NULL; op = op->next) {
                if (op->type == 0x68)
                    break;
            }
            if (op == NULL)
                return 0;
            if (op->type == 0x68 && op->cb != NULL) {
                arg = ((void * (*)(u32))gsimalloc)(0x10);
                cb3.callback = op->cb;
                cb3.param = op->param;
                arg->count = count;
                arg->keys = keys;
                arg->vals = vals;
                arg->id = peer->profile;
                gpiAddCallback((u8 **)conn, cb3, arg, NULL, 0xe);
                gpiPeerRemoveOp((UnkList_020a9a44 *)peer, (GTI2Socket *)op);
            }
        }
    }
    return 0;
}

int gpiAuthBuddyRequest(u8 **p, int a1) {
    u8 *o = *p;
    GPIProfile *it;
    int r;
    if (!gpiGetProfile((W36Obj *)p, a1, (void **)&it)) {
        gpiSetErrorString((u8 *)p, (s32)data_021102dc);
        return 2;
    }
    if (it->authSig == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_021102dc);
        return 2;
    }
    r = gpiSendAuthBuddyRequest(p, it);
    if (r != 0)
        return r;
    it->requestCount--;
    if (*(u32 *)(o + 0x100) == 0 && it->requestCount <= 0) {
        gsifree((s32)it->authSig);
        it->authSig = 0;
        if (gpiCanFreeProfile((u8 *)it))
            gpiRemoveProfile((u8 *)p, (s32)it);
    }
    return 0;
}

BOOL gpiFixBuddyIndices(void *p, Item_020a5594 *it, s32 lim) {
    if (it->a != 0 && *it->a > lim)
        (*it->a)--;
    else if (it->b != 0 && *it->b > lim)
        (*it->b)--;
    return TRUE;
}

int gpiDeleteBuddy(u8 **p, u32 a1, s32 mode) {
    GPIProfile *it;
    u8 *o;
    s32 id;
    o = *p;
    if (!gpiGetProfile((W36Obj *)p, a1, (void **)&it)) {
        gpiSetErrorString((u8 *)p, (s32)data_021102dc);
        return 2;
    }
    if (mode == 1) {
        gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0211031c);
        gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_0211016c);
        gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
        gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110328);
        gpiAppendIntToBuffer(p, o + 0x210, it->profileId);
        gpiAppendStringToBuffer((s32)p, (s32)(o + 0x210), (s32)data_02110190);
    }
    if (it->buddyStatus != 0) {
        id = it->buddyStatus->buddyIndex;
        gsifree((s32)it->buddyStatus->statusString);
        it->buddyStatus->statusString = 0;
        gsifree((s32)it->buddyStatus->locationString);
        it->buddyStatus->locationString = 0;
        gsifree((s32)it->buddyStatus);
        it->buddyStatus = 0;
        if (gpiCanFreeProfile((u8 *)it))
            gpiRemoveProfile((u8 *)p, (s32)it);
        (*(s32 *)(o + 0x5d0))--;
        gpiProfileMap((W36Obj *)p, gpiFixBuddyIndices, (void *)id);
    }
    if (it->buddyStatusInfo != 0) {
        id = it->buddyStatusInfo->buddyIndex;
        gsifree((s32)it->buddyStatusInfo->richStatus);
        it->buddyStatusInfo->richStatus = 0;
        gsifree((s32)it->buddyStatusInfo->gameType);
        it->buddyStatusInfo->gameType = 0;
        gsifree((s32)it->buddyStatusInfo->gameVariant);
        it->buddyStatusInfo->gameVariant = 0;
        gsifree((s32)it->buddyStatusInfo->gameMapName);
        it->buddyStatusInfo->gameMapName = 0;
        gsifree((s32)it->buddyStatusInfo);
        it->buddyStatusInfo = 0;
        if (it->buddyStatusInfo->extendedInfoKeys != 0) {
            ArrayFree(it->buddyStatusInfo->extendedInfoKeys);
            it->buddyStatusInfo->extendedInfoKeys = 0;
        }
        if (gpiCanFreeProfile((u8 *)it))
            gpiRemoveProfile((u8 *)p, (s32)it);
        (*(s32 *)(o + 0x5d0))--;
        gpiProfileMap((W36Obj *)p, gpiFixBuddyIndices, (void *)id);
    }
    return 0;
}

#pragma thumb reset

