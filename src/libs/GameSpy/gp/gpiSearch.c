#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiSearch.h"
#include "libs/GameSpy/common/gsAvailable.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpi.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/GameSpy/gt2/gt2Message.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroWiFi/SOC/soc.h"

typedef struct A2_020aa2f4 A2_020aa2f4;
typedef struct A3_020aa2f4 A3_020aa2f4;
typedef struct A4_020aa2f4 A4_020aa2f4;
typedef struct A7_020aa2f4 A7_020aa2f4;
typedef struct A8_020aa2f4 A8_020aa2f4;
typedef struct Data_020aa2f4 Data_020aa2f4;
typedef struct Host_020a9f80 Host_020a9f80;
typedef struct Node_020ab950 Node_020ab950;
typedef struct Res_020aa2f4 Res_020aa2f4;
typedef struct SockAddr_020a9f80 SockAddr_020a9f80;
typedef struct Sock_020ab950 Sock_020ab950;

typedef void (*CbFn_020aa2f4)(void *conn, void *arg, u32 param);

struct Data_020aa2f4 {
    s32 type;              /* 0x000 */
    s32 sock;              /* 0x004 */
    GPIBuffer in;       /* 0x008 */
    GPIBuffer out;      /* 0x018 */
    char s28[0x1f];        /* 0x028 */
    char s47[0x15];        /* 0x047 */
    char s5c[0x33];        /* 0x05c */
    char s8f[0x1f];        /* 0x08f */
    char sae[0x1f];        /* 0x0ae */
    char scd[0x1f];        /* 0x0cd */
    char sec[0x48];        /* 0x0ec */
    s32 f134;              /* 0x134 */
    s32 f138;              /* 0x138 */
    s32 f13c;              /* 0x13c */
    s32 f140;              /* 0x140 */
    s32 f144;              /* 0x144 */
    u32 f148;              /* 0x148 */
    s32 *f14c;             /* 0x14c */
    s32 f150;              /* 0x150 */
};

struct Res_020aa2f4 {
    s32 f0;
    s32 num;
    s32 more;
    u8 *list;
};

struct A2_020aa2f4 {
    s32 f0;
    char s4[0x34];
    s32 f38;
};

struct A3_020aa2f4 {
    s32 f0;
    char s4[0x34];
    s32 num;
    char **f3c;
    char **f40;
};

struct A4_020aa2f4 {
    s32 f0;
    s32 f4;
    s32 num;
    u8 *list;
};

struct A7_020aa2f4 {
    s32 f0;
    s32 num;
    u8 *list;
};

struct A8_020aa2f4 {
    s32 f0;
    s32 num;
    char **list;
};

struct Sock_020ab950 {
    u8 pad0[0x140];
    s32 f140;
    s32 f144;
};

struct Node_020ab950 {
    s32 f0;
    Sock_020ab950 *s;
    u8 pad8[0x14 - 8];
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    struct Node_020ab950 *next;
};

struct SockAddr_020a9f80 {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
};

struct Host_020a9f80 {
    u8 pad0[0xc];
    u32 **addrList;
};

#pragma thumb on

int gpiStartProfileSearch(u8 **p, GPIOperation *x) {
    GPISearchData *s;
    Host_020a9f80 *h;
    s32 e;
    s = x->data;
    s->inputBuffer.size = 0x1000;
    s->inputBuffer.buffer = ((void * (*)(u32))gsimalloc)(0x1000 + 1);
    if (s->inputBuffer.buffer == 0) {
        gpiSetErrorString((u8 *)p, (s32)data_021110dc);
        return 1;
    }
    s->sock = ((s32 (*)(s32, s32, s32))socket)(2, 1, 0);
    if (s->sock == -1) {
        gpiSetError((u8 *)p, 5, (s32)data_021110ec);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    if (SetSockBlocking(s->sock, 0) == 0) {
        gpiSetError((u8 *)p, 5, (s32)data_02111114);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = (Host_020a9f80 *)SOC_GetHostByName(GPSearchManagerHostname);
    if (h == 0) {
        gpiSetError((u8 *)p, 5, (s32)data_02111148);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    {
        SockAddr_020a9f80 addr = {0};
        addr.family = 2;
        addr.addr = **h->addrList;
        addr.port = 0xcd74;
        if (connect(s->sock, (const W33SockAddr *)&addr, 8) == -1) {
            e = ((s32 (*)(s32))GOAGetLastError)(s->sock);
            if (e != -6 && e != -26 && e != -76) {
                gpiSetError((u8 *)p, 5, (s32)data_02111178);
                gpiCallErrorCallback(p, 3, 1);
                return 3;
            }
        }
    }
    x->state = 1;
    s->searchStartTime = current_time();
    return 0;
}

int gpiInitSearchData(void *p, GPISearchData **out, s32 type) {
    GPISearchData *m = ((void * (*)(u32))gsimalloc)(sizeof(GPISearchData));
    if (m == 0) {
        gpiSetErrorString(p, (s32)data_021110dc);
        return 1;
    }
    ((void (*)(void *, int, u32))memset)(m, 0, sizeof(GPISearchData));
    m->type = type;
    m->sock = -1;
    m->inputBuffer.buffer = 0;
    m->inputBuffer.len = 0;
    m->inputBuffer.pos = 0;
    m->inputBuffer.size = 0;
    m->outputBuffer.len = 0;
    m->outputBuffer.pos = 0;
    m->outputBuffer.size = 0x1000;
    m->outputBuffer.buffer = ((void * (*)(u32))gsimalloc)(0x1001);
    if (m->outputBuffer.buffer == 0) {
        gpiSetErrorString(p, (s32)data_021110dc);
        return 1;
    }
    m->processing = 0;
    m->remove = 0;
    *out = m;
    return 0;
}

int gpiStartSearch(u8 **p, u32 a, u32 b, u32 c, u32 e) {
    GPIOperation *r;
    int ret;
    (*(s32 *)(*p + 0x238))++;
    ret = gpiAddOperation(p, 3, a, &r, b, c, e);
    if (ret != 0) {
        return ret;
    }
    ret = gpiStartProfileSearch(p, r);
    if (ret != 0) {
        return ret;
    }
    if (r->blocking != 0) {
        ret = gpiProcess(p, r->id);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

int gpiProfileSearch(u8 **p, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5,
                  s32 v6, s32 v7, s32 v8, s32 v9, s32 v10) {
    u8 *req;
    int r;
    if ((s1 == 0 || s1[0] == 0) && (s3 == 0 || s3[0] == 0) && (s4 == 0 || s4[0] == 0) &&
        (s5 == 0 || s5[0] == 0) && v6 == 0 && (s2 == 0 || s2[0] == 0)) {
        gpiSetErrorString((u8 *)p, (s32)data_021111a0);
        return 2;
    }
    r = gpiInitSearchData(p, (GPISearchData **)&req, 1);
    if (r != 0)
        return r;
    if (s1 == 0)
        req[0x28] = 0;
    else
        strzcpy((s32)(req + 0x28), (s32)s1, 0x1f);
    if (s2 == 0)
        req[0x47] = 0;
    else
        strzcpy((s32)(req + 0x47), (s32)s2, 0x15);
    if (s3 == 0)
        req[0x5c] = 0;
    else
        strzcpy((s32)(req + 0x5c), (s32)s3, 0x33);
    _strlwr((char *)(req + 0x5c));
    if (s4 == 0)
        req[0x8f] = 0;
    else
        strzcpy((s32)(req + 0x8f), (s32)s4, 0x1f);
    if (s5 == 0)
        req[0xae] = 0;
    else
        strzcpy((s32)(req + 0xae), (s32)s5, 0x1f);
    *(s32 *)(req + 0x134) = v6;
    if (v7 < 0)
        v7 = 0;
    *(s32 *)(req + 0x138) = v7;
    r = gpiStartSearch(p, (u32)req, v8, v9, v10);
    if (r != 0)
        return r;
    return 0;
}

int gpiOthersList(u8 **p, u32 a, u32 b, u32 c, u32 d, u32 e) {
    GPISearchData *m;
    int ret = gpiInitSearchData(p, &m, 9);
    if (ret != 0) {
        return ret;
    }
    m->revBuddyProfileIds = (int *)a;
    m->numOfRevBuddyProfiles = b;
    ret = gpiStartSearch(p, (u32)m, c, d, e);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

int gpiProcessSearch(Conn_020aa2f4 **conn, GPIOperation *op) {
    char key[0x200];
    char val[0x200];
    char enc[0x2d];
    Res_020aa2f4 res;
    s32 cst;
    s32 idx;
    GPICallback cb1;
    s32 len;
    s32 st;
    GPICallback cb8, cb9, cb7, cb6, cb5, cb4, cb3, cb2;
    s32 save;
    BOOL loop;
    Conn_020aa2f4 *ic;
    BOOL stop;
    u8 *m;
    u8 *m9;
    int i;
    Data_020aa2f4 *d;
    int r;
    int done = 0; /* dead store, fixes the slot order of done and i */

    ic = *conn;
    d = op->data;
    /* switch, not ?: -- keeps loop in its own stack slot */
    switch (op->blocking) {
    default:
        loop = TRUE;
        break;
    case 0:
        loop = FALSE;
        break;
    }
    if (op->blocking == 0 && ((u32 (*)(void))current_time)() - d->f148 > 60000) {
        d->f144 = 1;
        gpiSetError((u8 *)conn, 0xd02, (s32)data_021111b4);
        gpiCallErrorCallback((u8 **)conn, 3, 0);
        return 3;
    }
    do {
        r = gpiSendFromBuffer(conn, (void *)d->sock, &d->out, &st, 1, data_021111cc);
        if (r != 0)
            return r;
        if (op->state == 1) {
            r = gpiCheckSocketConnect(conn, d->sock, &cst);
            if (r != 0)
                return r;
            if (cst == 4) {
                gpiSetError((u8 *)conn, 0xd01, (s32)data_021111d0);
                gpiCallErrorCallback((u8 **)conn, 4, 0);
                return 4;
            }
            if (cst != 3)
                goto next;
            if (d->type == 1) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021111fc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111208);
                gpiAppendIntToBuffer(conn, &d->out, ic->f198);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111214);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a0);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111220);
                gpiAppendIntToBuffer(conn, &d->out, ic->f60c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111230);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a4);
                if (d->s28[0]) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_0211123c);
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s28);
                }
                if (d->s47[0]) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111244);
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s47);
                }
                if (d->s5c[0]) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111254);
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s5c);
                }
                if (d->s8f[0]) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_0211125c);
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s8f);
                }
                if (d->sae[0]) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111268);
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->sae);
                }
                if (d->f134) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111274);
                    gpiAppendIntToBuffer(conn, &d->out, d->f134);
                }
                if (d->f138 > 0) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111280);
                    gpiAppendIntToBuffer(conn, &d->out, d->f138);
                }
            } else if (d->type == 2) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111288);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111254);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s5c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111230);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a4);
            } else if (d->type == 3) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111290);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111254);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s5c);
                gpiEncodeString(d->scd, enc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111298);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, enc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111220);
                gpiAppendIntToBuffer(conn, &d->out, ic->f60c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111230);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a4);
            } else if (d->type == 4) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112a4);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111208);
                gpiAppendIntToBuffer(conn, &d->out, ic->f198);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111214);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a0);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112b0);
                gpiAppendIntToBuffer(conn, &d->out, d->f13c);
            } else if (d->type == 5) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112bc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_0211123c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s28);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111254);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s5c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111230);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a4);
                gpiEncodeString(d->scd, enc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111298);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, enc);
            } else if (d->type == 6) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112c4);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_0211123c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s28);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111254);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s5c);
                gpiEncodeString(d->scd, enc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111298);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, enc);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112d0);
                gpiAppendIntToBuffer(conn, &d->out, ic->f608);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111220);
                gpiAppendIntToBuffer(conn, &d->out, ic->f60c);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111244);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s47);
                if (d->sec[0]) {
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112dc);
                    ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->sec);
                }
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111230);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a4);
            } else if (d->type == 7) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112e4);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111208);
                gpiAppendIntToBuffer(conn, &d->out, ic->f198);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111214);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a0);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111220);
                gpiAppendIntToBuffer(conn, &d->out, ic->f60c);
            } else if (d->type == 9) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_021112f0);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111208);
                gpiAppendIntToBuffer(conn, &d->out, ic->f198);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111214);
                gpiAppendIntToBuffer(conn, &d->out, ic->f1a0);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111300);
                gpiAppendIntToBuffer(conn, &d->out, d->f150);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_0211130c);
                if (d->f14c) {
                    gpiAppendIntToBuffer(conn, &d->out, d->f14c[0]);
                    for (i = 1; i < d->f150; i++) {
                        ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111314);
                        gpiAppendIntToBuffer(conn, &d->out, d->f14c[i]);
                    }
                }
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111220);
                gpiAppendIntToBuffer(conn, &d->out, ic->f60c);
            } else if (d->type == 8) {
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111318);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111328);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, d->s47);
                ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111220);
                gpiAppendIntToBuffer(conn, &d->out, ic->f60c);
            }
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111338);
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, __GSIACGamename);
            ((void (*)(void *, void *, const char *))gpiAppendStringToBuffer)(conn, &d->out, data_02111344);
            op->state = 4;
        } else if (op->state == 4) {
            r = gpiRecvToBuffer((u8 **)conn, d->sock, &d->in, &len, &st, data_021111cc);
            if (r != 0) {
                if (r != 3)
                    return r;
                gpiSetError((u8 *)conn, 0xd01, (s32)data_0211134c);
                gpiCallErrorCallback((u8 **)conn, 3, 0);
                return 3;
            }
            if (op->blocking && ((u32 (*)(void))current_time)() - d->f148 > 60000) {
                d->f144 = 1;
                gpiSetError((u8 *)conn, 0xd02, (s32)data_021111b4);
                gpiCallErrorCallback((u8 **)conn, 3, 0);
                return 3;
            }
            if (strstr(d->in.buffer, data_02111344) == 0)
                goto next;
            done = 0;
            idx = 0;
            op->state = 5;
            if (gpiCheckForError((u8 **)conn, d->in.buffer, 1)) {
                d->f144 = 1;
                return 4;
            }
            if (d->type == 1) {
                s32 more;
                res.f0 = 0;
                res.num = 0;
                res.list = 0;
                res.more = 0x601;
                do {
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111378) == 0) {
                        r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111380) == 0 && ((s32 (*)(const char *, const char *))strcmp)(val, data_02111388) != 0)
                            res.more = 0x600;
                        done = 1;
                    } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211138c) == 0) {
                        u8 *p;
                        res.num++;
                        p = ((void * (*)(void *, u32))gsirealloc)(res.list, res.num * 0xac);
                        res.list = p;
                        if (p == 0) {
                            ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                            return 1;
                        }
                        m = p + (res.num - 1) * 0xac;
                        ((void (*)(void *, int, u32))memset)(m, 0, 0xac);
                        *(s32 *)m = ((s32 (*)(const char *))atoi)(val);
                        stop = FALSE;
                        do {
                            save = idx;
                            r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                            if (r != 0)
                                return r;
                            if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111390) == 0)
                                ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 4, val, 0x1f);
                            else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111398) == 0)
                                ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x23, val, 0x15);
                            else if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113a4) == 0)
                                ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x38, val, 0x1f);
                            else if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113b0) == 0)
                                ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x57, val, 0x1f);
                            else if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113bc) == 0)
                                ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x76, val, 0x33);
                            else if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211138c) == 0 || ((s32 (*)(const char *, const char *))strcmp)(key, data_02111378) == 0) {
                                stop = TRUE;
                                idx = save;
                            }
                        } while (!stop);
                    } else {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                } while (!done);
                more = res.more;
                cb1 = op->callback;
                if (cb1.callback)
                    ((CbFn_020aa2f4)cb1.callback)(conn, &res, (u32)cb1.param);
                if (more == 0x600 && res.more == 0x600) {
                    r = gpiProfileSearch((u8 **)conn, d->s28, d->s47, d->s5c, d->s8f, d->sae, d->f134, res.num + d->f138,
                                      op->blocking, (u32)op->callback.callback, (u32)op->callback.param);
                    if (r != 0)
                        return r;
                }
                ((void (*)(void *))gsifree)(res.list);
                res.list = 0;
            } else if (d->type == 2) {
                A2_020aa2f4 *a;
                cb2 = op->callback;
                if (cb2.callback) {
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113ec) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    a = ((void * (*)(u32))gsimalloc)(0x3c);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    ((void (*)(char *, const char *, u32))strzcpy)(a->s4, d->s5c, 0x33);
                    if (val[0] == '0')
                        a->f38 = 0;
                    else
                        a->f38 = 1;
                    r = gpiAddCallback((u8 **)conn, cb2, a, (u8 *)op, 0);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 3) {
                A3_020aa2f4 *a;
                cb3 = op->callback;
                if (cb3.callback) {
                    a = ((void * (*)(u32))gsimalloc)(0x44);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    strcpy(a->s4, d->s5c);
                    a->num = 0;
                    a->f3c = 0;
                    a->f40 = 0;
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113f0) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    do {
                        r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111390) == 0) {
                            char **pp;
                            char *s;
                            pp = ((void * (*)(void *, u32))gsirealloc)(a->f3c, (a->num + 1) * 4);
                            if (pp == 0) {
                                ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                return 1;
                            }
                            a->f3c = pp;
                            s = ((void * (*)(u32))gsimalloc)(0x1f);
                            if (s == 0) {
                                ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                return 1;
                            }
                            a->f3c[a->num] = s;
                            ((void (*)(char *, const char *, u32))strzcpy)(a->f3c[a->num], val, 0x1f);
                            a->num++;
                        } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111398) == 0) {
                            if (a->num > 0) {
                                char **pp;
                                char *s;
                                pp = ((void * (*)(void *, u32))gsirealloc)(a->f40, a->num * 4);
                                if (pp == 0) {
                                    ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                    return 1;
                                }
                                a->f40 = pp;
                                s = ((void * (*)(u32))gsimalloc)(0x15);
                                if (s == 0) {
                                    ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                    return 1;
                                }
                                a->f40[a->num - 1] = s;
                                ((void (*)(char *, const char *, u32))strzcpy)(a->f40[a->num - 1], val, 0x15);
                            }
                        } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113f4) == 0) {
                            done = 1;
                        } else {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = gpiAddCallback((u8 **)conn, cb3, a, (u8 *)op, 3);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 4) {
                A4_020aa2f4 *a;
                cb4 = op->callback;
                if (cb4.callback) {
                    a = ((void * (*)(u32))gsimalloc)(0x10);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->f4 = d->f13c;
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    do {
                        r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113fc) == 0) {
                            done = 1;
                        } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111404) == 0) {
                            u8 *p;
                            u8 *m;
                            a->num++;
                            p = ((void * (*)(void *, u32))gsirealloc)(a->list, a->num * 0x128);
                            a->list = p;
                            if (p == 0) {
                                ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                return 1;
                            }
                            m = p + (a->num - 1) * 0x128;
                            ((void (*)(void *, int, u32))memset)(m, 0, 0x128);
                            *(s32 *)(m + 0x24) = 1;
                            *(s32 *)m = ((s32 (*)(const char *))atoi)(val);
                            stop = FALSE;
                            do {
                                save = idx;
                                r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                                if (r != 0)
                                    return r;
                                if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111408) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x28, val, 0x100);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111390) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 4, val, 0x1f);
                                if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111410) == 0)
                                    *(s32 *)(m + 0x24) = ((s32 (*)(const char *))atoi)(val);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111404) == 0 || ((s32 (*)(const char *, const char *))strcmp)(key, data_021113fc) == 0) {
                                    stop = TRUE;
                                    idx = save;
                                }
                            } while (!stop);
                        } else {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = gpiAddCallback((u8 **)conn, cb4, a, (u8 *)op, 4);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 5) {
                GTI2Socket *a;
                s32 code;
                cb5 = op->callback;
                if (cb5.callback) {
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211141c) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    code = ((s32 (*)(const char *))atoi)(val);
                    if (code != 0) {
                        ic->f5b8 = code;
                    } else {
                        if (!gpiValueForKey(d->in.buffer, data_02111420, val, 0x200)) {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                        done = ((s32 (*)(const char *))atoi)(val);
                    }
                    a = ((void * (*)(u32))gsimalloc)(8);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->socket = code;
                    a->ip = done;
                    r = gpiAddCallback((u8 **)conn, cb5, a, (u8 *)op, 0);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 6) {
                GTI2Socket *a;
                s32 code;
                s32 pid;
                cb6 = op->callback;
                if (cb6.callback) {
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111428) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    code = ((s32 (*)(const char *))atoi)(val);
                    if (code != 0)
                        ic->f5b8 = code;
                    if (!gpiValueForKey(d->in.buffer, data_02111420, val, 0x200)) {
                        if (code == 0) {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                        pid = 0;
                    } else {
                        pid = ((s32 (*)(const char *))atoi)(val);
                    }
                    a = ((void * (*)(u32))gsimalloc)(8);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->socket = code;
                    a->ip = pid;
                    r = gpiAddCallback((u8 **)conn, cb6, a, (u8 *)op, 0);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 7) {
                A7_020aa2f4 *a;
                cb7 = op->callback;
                if (cb7.callback) {
                    a = ((void * (*)(u32))gsimalloc)(0xc);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211142c) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    do {
                        r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111434) == 0) {
                            done = 1;
                        } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211143c) == 0) {
                            u8 *p;
                            p = ((void * (*)(void *, u32))gsirealloc)(a->list, (a->num + 1) * 0xac);
                            if (p == 0) {
                                ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                return 1;
                            }
                            a->list = p;
                            m = p + a->num * 0xac;
                            ((void (*)(void *, int, u32))memset)(m, 0, 0xac);
                            a->num++;
                            *(s32 *)m = ((s32 (*)(const char *))atoi)(val);
                            stop = FALSE;
                            do {
                                save = idx;
                                r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                                if (r != 0)
                                    return r;
                                if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111390) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 4, val, 0x1f);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111398) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x23, val, 0x15);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111440) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x38, val, 0x1f);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111448) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x57, val, 0x1f);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_021113bc) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m + 0x76, val, 0x33);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211143c) == 0 || ((s32 (*)(const char *, const char *))strcmp)(key, data_02111434) == 0) {
                                    stop = TRUE;
                                    idx = save;
                                }
                            } while (!stop);
                        } else {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = gpiAddCallback((u8 **)conn, cb7, a, (u8 *)op, 8);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 9) {
                A7_020aa2f4 *a;
                cb9 = op->callback;
                if (cb9.callback) {
                    a = ((void * (*)(u32))gsimalloc)(0xc);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111450) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    do {
                        r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211145c) == 0) {
                            done = 1;
                        } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211143c) == 0) {
                            u8 *p;
                            u8 *q;
                            u32 n;
                            p = ((void * (*)(void *, u32))gsirealloc)(a->list, (a->num + 1) * 0x1c);
                            if (p == 0) {
                                ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                return 1;
                            }
                            a->list = p;
                            m9 = p + a->num * 0x1c;
                            q = m9;
                            n = 0x1c;
                            do {
                                *q++ = 0;
                            } while (--n);
                            a->num++;
                            *(s32 *)m9 = ((s32 (*)(const char *))atoi)(val);
                            stop = FALSE;
                            do {
                                save = idx;
                                r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                                if (r != 0)
                                    return r;
                                if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111398) == 0)
                                    ((void (*)(char *, const char *, u32))strzcpy)((char *)m9 + 4, val, 0x15);
                                else if (((s32 (*)(const char *, const char *))strcmp)(key, data_0211143c) == 0 || ((s32 (*)(const char *, const char *))strcmp)(key, data_0211145c) == 0) {
                                    stop = TRUE;
                                    idx = save;
                                }
                            } while (!stop);
                        } else {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = gpiAddCallback((u8 **)conn, cb9, a, (u8 *)op, 0xd);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 8) {
                A8_020aa2f4 *a;
                cb8 = op->callback;
                if (cb8.callback) {
                    a = ((void * (*)(u32))gsimalloc)(0xc);
                    if (a == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111464) != 0) {
                        gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                        gpiCallErrorCallback((u8 **)conn, 3, 1);
                        return 3;
                    }
                    a->num = ((s32 (*)(const char *))atoi)(val);
                    a->list = ((void * (*)(u32))gsimalloc)(a->num * 4);
                    if (a->list == 0) {
                        ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                        return 1;
                    }
                    i = 0;
                    done = FALSE;
                    do {
                        r = gpiReadKeyAndValue((u8 **)conn, d->in.buffer, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111390) == 0) {
                            a->list[i] = ((void * (*)(u32))gsimalloc)(0x15);
                            if (a->list[i] == 0) {
                                ((void (*)(void *, const char *))gpiSetErrorString)(conn, data_021110dc);
                                return 1;
                            }
                            ((void (*)(char *, const char *, u32))strzcpy)(a->list[i], val, 0x15);
                            i++;
                        } else if (((s32 (*)(const char *, const char *))strcmp)(key, data_02111468) == 0) {
                            a->num = i;
                            done = TRUE;
                        } else {
                            gpiSetError((u8 *)conn, 1, (s32)data_021113c4);
                            gpiCallErrorCallback((u8 **)conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = gpiAddCallback((u8 **)conn, cb8, a, (u8 *)op, 9);
                    if (r != 0)
                        return r;
                }
            }
            d->f144 = 1;
            loop = FALSE;
        }
    next:
        if (loop)
            ((void (*)(s32))msleep)(10);
    } while (loop);
    return 0;
}

int gpiProcessSearches(u8 **p) {
    u8 *o;
    Node_020ab950 **arr;
    Node_020ab950 *q;
    s32 cnt;
    s32 n;
    s32 i;
    int r;
    o = *p;
    n = 0;
    cnt = *(s32 *)(o + 0x238);
    if (cnt > 0) {
        arr = ((void * (*)(u32))gsimalloc)(cnt * 4);
        if (arr == 0) {
            gpiSetErrorString((u8 *)p, (s32)data_021110dc);
            return 1;
        }
        for (q = *(Node_020ab950 **)(o + 0x5c4); q != 0; q = q->next) {
            if (q->f0 == 3 && q->f14 != 5 && q->s->f140 == 0) {
                arr[n++] = q;
                q->s->f140 = 1;
            }
        }
        for (i = 0; i < n; i++) {
            r = gpiProcessSearch((Conn_020aa2f4 **)p, (GPIOperation *)arr[i]);
            if (r != 0)
                arr[i]->f1c = r;
        }
        for (i = 0; i < n; i++) {
            Sock_020ab950 *s = arr[i]->s;
            s->f140 = 0;
            if (s->f144 != 0)
                gpiRemoveOperation(p, (GPIOperation *)arr[i]);
        }
        gsifree((s32)arr);
    }
    return 0;
}

#pragma thumb reset

