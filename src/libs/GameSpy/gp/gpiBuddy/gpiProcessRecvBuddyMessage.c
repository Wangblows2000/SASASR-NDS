#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    void *cb;
    void *param;
} Cb_020a40c0;

typedef struct {
    s32 index;
    s32 status;
    char *statusString;
    char *locationString;
    u32 ip;
    u16 port;
    s32 flags;
} Status_020a40c0;

typedef struct {
    s32 id;
    u8 pad4[4];
    Status_020a40c0 *status;    /* 0x08 */
    s32 *info;                  /* 0x0c */
    u8 pad10[4];
    char *sig;                  /* 0x14 */
    s32 requests;               /* 0x18 */
} Prof_020a40c0;

typedef struct {
    s32 id;
    s32 date;
    char *msg;
} MsgArg_020a40c0;

typedef struct {
    s32 id;
    s32 date;
    char reason[0x404];
} ReqArg_020a40c0;

typedef struct {
    s32 id;
    s32 date;
} DateArg_020a40c0;

typedef struct {
    s32 id;
    s32 date;
    s32 index;
} StatusArg_020a40c0;

typedef struct {
    s32 id;
    s32 product;
    char location[0x100];
} InviteArg_020a40c0;

typedef struct {
    u8 pad0[0x1b0];
    Cb_020a40c0 cbRequest;  /* 0x1b0 */
    Cb_020a40c0 cbStatus;   /* 0x1b8 */
    Cb_020a40c0 cbMessage;  /* 0x1c0 */
    Cb_020a40c0 cbUtm;      /* 0x1c8 */
    Cb_020a40c0 cbInvite;   /* 0x1d0 */
    u8 pad1d8[8];
    Cb_020a40c0 cbAuth;     /* 0x1e0 */
    Cb_020a40c0 cbRevoke;   /* 0x1e8 */
    u8 pad1f0[0x5d0 - 0x1f0];
    s32 nextIndex;          /* 0x5d0 */
} Conn_020a40c0;

extern char data_02110198[];
extern char data_021101a0[];
extern char data_021101d0[];
extern char data_021101d4[];
extern char data_021101dc[];
extern char data_021101ec[];
extern char data_021101f4[];
extern char data_02110200[];
extern char data_02110204[];
extern char data_0211020c[];
extern char data_02110214[];
extern char data_0211021c[];
extern char data_02110220[];
extern char data_02110228[];
extern char data_0211022c[];

s32 gsiTimeInSec(int a);
BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
void strzcpy(char *dst, const char *src, int n);
Prof_020a40c0 *gpiProfileListAdd(W97Conn **c, s32 id);
void *gsimalloc(u32 size);
void gpiRemoveBuddyStatusInfo(void *p);
void gsifree(void *p);
char *goastrdup(const char *s);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
s32 gpiAddCallback(W97Conn **c, Cb_020a40c0 cb, void *arg, void *op, s32 type);
s32 gpiSendBuddyMessage(W97Conn **c, s32 id, s32 type, const char *msg, s32 a, s32 b);

#define SWAP32(x) ((((u32)(x) >> 24) & 0xff) | (((u32)(x) >> 8) & 0x0000ff00) | (((u32)(x) << 8) & 0x00ff0000) | (((u32)(x) << 24) & 0xff000000))

static inline u16 Swap16(u16 x) {
    return (u16)(((x >> 8) & 0xff) | ((x << 8) & 0xff00));
}

#define FAIL() \
    { \
        gpiSetError(conn, 1, data_021101a0); \
        gpiCallErrorCallback(conn, 3, 1); \
        return 3; \
    }

#define NOMEM() \
    { \
        gpiSetErrorString(conn, data_021101dc); \
        return 1; \
    }

s32 gpiProcessRecvBuddyMessage(W97Conn **conn, char *in) {
    char buf[0x1000];
    char str[0x100];
    char num[0x10];
    Cb_020a40c0 message;
    Cb_020a40c0 invite;
    Cb_020a40c0 status;
    Cb_020a40c0 revoke;
    Cb_020a40c0 auth;
    Cb_020a40c0 request;
    Cb_020a40c0 utm;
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
    type = atoi(buf);
    if (!gpiValueForKey(in, data_021101d0, buf, sizeof(buf)))
        FAIL();
    id = atoi(buf);
    if (gpiValueForKey(in, data_021101d4, buf, sizeof(buf)))
        date = atoi(buf);
    else
        date = gsiTimeInSec(0);

    switch (type) {
    case 1: {
        message = c->cbMessage;
        if (message.cb != NULL) {
            MsgArg_020a40c0 *arg = gsimalloc(sizeof(MsgArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
                FAIL();
            arg->msg = gsimalloc(strlen(buf) + 1);
            if (arg->msg == NULL)
                NOMEM();
            strcpy(arg->msg, buf);
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback(conn, message, arg, NULL, 2);
            if (r != 0)
                return r;
        }
        break;
    }
    case 5: {
        utm = c->cbUtm;
        if (utm.cb != NULL) {
            MsgArg_020a40c0 *arg = gsimalloc(sizeof(MsgArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
                FAIL();
            arg->msg = gsimalloc(strlen(buf) + 1);
            if (arg->msg == NULL)
                NOMEM();
            strcpy(arg->msg, buf);
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback(conn, utm, arg, NULL, 11);
            if (r != 0)
                return r;
        }
        break;
    }
    case 2: {
        prof = gpiProfileListAdd(conn, id);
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
        gsifree(prof->sig);
        prof->sig = NULL;
        prof->sig = goastrdup(p + 8);
        prof->requests++;
        request = c->cbRequest;
        if (request.cb != NULL) {
            ReqArg_020a40c0 *arg = gsimalloc(sizeof(ReqArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            strzcpy(arg->reason, buf, 0x401);
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback(conn, request, arg, NULL, 6);
            if (r != 0)
                return r;
        }
        break;
    }
    case 4: {
        auth = c->cbAuth;
        if (auth.cb != NULL) {
            DateArg_020a40c0 *arg = gsimalloc(sizeof(DateArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback(conn, auth, arg, NULL, 10);
            if (r != 0)
                return r;
        }
        break;
    }
    case 6: {
        revoke = c->cbRevoke;
        if (revoke.cb != NULL) {
            DateArg_020a40c0 *arg = gsimalloc(sizeof(DateArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->date = date;
            r = gpiAddCallback(conn, revoke, arg, NULL, 12);
            if (r != 0)
                return r;
        }
        break;
    }
    case 100: {
        Status_020a40c0 *st;
        prof = gpiProfileListAdd(conn, id);
        if (prof == NULL)
            NOMEM();
        if (prof->status == NULL) {
            prof->status = gsimalloc(sizeof(Status_020a40c0));
            if (prof->status == NULL)
                NOMEM();
            __builtin__clear(prof->status, sizeof(Status_020a40c0));
            if (prof->info != NULL) {
                prof->status->index = *prof->info;
                gpiRemoveBuddyStatusInfo(prof->info);
                prof->info = NULL;
            } else {
                prof->status->index = c->nextIndex++;
            }
        }
        st = prof->status;
        if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
            FAIL();
        if (!gpiValueForKey(buf, data_02110200, num, sizeof(num)))
            FAIL();
        st->status = atoi(num);
        gsifree(st->statusString);
        st->statusString = NULL;
        if (!gpiValueForKey(buf, data_02110204, str, sizeof(str)))
            str[0] = 0;
        st->statusString = goastrdup(str);
        if (st->statusString == NULL)
            NOMEM();
        gsifree(st->locationString);
        st->locationString = NULL;
        if (!gpiValueForKey(buf, data_0211020c, str, sizeof(str)))
            str[0] = 0;
        st->locationString = goastrdup(str);
        if (st->locationString == NULL)
            NOMEM();
        if (!gpiValueForKey(buf, data_02110214, num, sizeof(num)))
            st->ip = 0;
        else
            st->ip = SWAP32(atoi(num));
        if (!gpiValueForKey(buf, data_0211021c, num, sizeof(num)))
            st->port = 0;
        else
            st->port = Swap16(atoi(num));
        if (!gpiValueForKey(buf, data_02110220, num, sizeof(num)))
            st->flags = 0;
        else
            st->flags = atoi(num);
        status = c->cbStatus;
        if (status.cb != NULL) {
            StatusArg_020a40c0 *arg = gsimalloc(sizeof(StatusArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->index = st->index;
            arg->date = date;
            r = gpiAddCallback(conn, status, arg, NULL, 5);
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
        product = atoi(p + 3);
        p = strstr(buf, data_02110228);
        if (p != NULL)
            strzcpy(str, p + 3, sizeof(str));
        else
            str[0] = 0;
        invite = c->cbInvite;
        if (invite.cb != NULL) {
            InviteArg_020a40c0 *arg = gsimalloc(sizeof(InviteArg_020a40c0));
            if (arg == NULL)
                NOMEM();
            arg->id = id;
            arg->product = product;
            strcpy(arg->location, str);
            r = gpiAddCallback(conn, invite, arg, NULL, 0);
            if (r != 0)
                return r;
        }
        break;
    }
    case 102:
        if (!gpiValueForKey(in, data_021101ec, buf, sizeof(buf)))
            FAIL();
        gpiSendBuddyMessage(conn, id, 0x67, data_0211022c, 0, 0);
        break;
    }
    return 0;
}

#pragma thumb reset
