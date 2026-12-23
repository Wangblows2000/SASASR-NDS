#include <nitro/types.h>
#include "libs/GameSpy/gstats/gstats.h"
#include "libs/GameSpy/common/darray.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gstats/gbucket.h"
#include "libs/GameSpy/gt2/gt2Buffer.h"
#include "libs/MSL/common/string.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct State_020ac7c8 State_020ac7c8;
typedef struct W36GsEnt W36GsEnt;
typedef struct W36GsState W36GsState;

struct State_020ac7c8 {
    u8 pad0[0x14];
    void *list;
};

typedef void (*Cb0_020ac7c8)(s32, s32, s32, s32, s32);

typedef void (*Cb1_020ac7c8)(s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef void (*Cb2_020ac7c8)(s32, s32, s32, s32, s32, s32, s32);

typedef void (*Cb3_020ac7c8)(s32, s32, s32, s32);

struct W36GsState {
    u8 pad0[0xc];
    W36GsCtx *ctx;
    u8 pad10[0x14 - 0x10];
    void *list;
    u8 pad18[0x20 - 0x18];
    s32 sel;
};

struct W36GsEnt {
    s32 a;
    s32 b;
    s32 c;
};

#pragma thumb on

s32 value_for_key_safe(void) {
    s32 t0 = ((s32 (*)())value_for_key)();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = (s32)data_02111668;
    }
    return v1;
}

void SocketReadable(void) {
    ((s32 (*)())CanReceiveOnSocket)();
}

char *FindFinal(char *s, s32 len) {
    char *p = s;
    s32 n = len - 6;
    if (n > 0) {
        do {
            if (p[0] == '\\' && p[1] == 'f' && p[2] == 'i' && p[3] == 'n' && p[4] == 'a' && p[5] == 'l' && p[6] == '\\') {
                return p;
            }
            p++;
        } while (p - s < n);
    }
    return 0;
}

s32 FindRequest(s32 a, s32 b, s32 c) {
    s32 i;
    GTI2Buffer *e;
    if ((*(W36GsState *)&sState_gstats).list == 0) {
        return -1;
    }
    for (i = 0; i < ArrayLength((*(W36GsState *)&sState_gstats).list); i++) {
        e = ArrayNth((*(W36GsState *)&sState_gstats).list, i);
        if ((s32)e->buffer == a && e->size == b && e->len == c) {
            return i;
        }
    }
    return -1;
}

void ProcessPlayerAuth(const char *s) {
    s32 x = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111670));
    s32 y = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111678));
    char *z = ((char * (*)(const char *, const char *))value_for_key_safe)(s, data_0211167c);
    s32 flag = 0;
    s32 idx = FindRequest(0, y, 0);
    if (idx != -1) {
        ((W36GsEnt *)ArrayNth((*(W36GsState *)&sState_gstats).list, idx))->c = x;
        if (x > 0) {
            flag = 1;
        }
        CallReqCallback(idx, flag, 0, (s32)z, 0);
    }
}

void ProcessGetPid(const char *s) {
    s32 x = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111684));
    s32 idx = FindRequest(3, ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111678)), 0);
    s32 flag = 0;
    if (idx != -1) {
        ((W36GsEnt *)ArrayNth((*(W36GsState *)&sState_gstats).list, idx))->c = x;
        if (x > 0) {
            flag = 1;
        }
        CallReqCallback(idx, flag, 0, 0, 0);
    }
}

void ProcessGetData(const char *s) {
    s32 a = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_0211168c));
    s32 b = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111678));
    s32 c = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111694));
    s32 d = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111698));
    s32 idx = FindRequest(1, b, c);
    if (idx != -1) {
        s32 e = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_0211169c));
        char *f = strstr(s, data_021116a4);
        const char *str;
        if (f == 0) {
            e = 0;
            str = data_02111668;
        } else {
            str = f + 6;
        }
        CallReqCallback(idx, a, d, (s32)str, e);
    }
}

void ProcessSetData(const char *s) {
    s32 a = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_021116ac));
    s32 b = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111694));
    s32 c = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111678));
    s32 d = ((int (*)(const char *))atoi)(((char * (*)(const char *, const char *))value_for_key_safe)(s, data_02111698));
    s32 idx = FindRequest(2, c, b);
    if (idx != -1) {
        CallReqCallback(idx, a, d, 0, 0);
    }
}

void ProcessStatement(char *s, s32 len) {
    s[len] = 0;
    if (strncmp(s, data_021116b4, 8) == 0) {
        ((void (*)(char *, s32))ProcessPlayerAuth)(s, len);
    } else if (strncmp(s, data_021116c0, 9) == 0) {
        ((void (*)(char *, s32))ProcessGetPid)(s, len);
    } else if (strncmp(s, data_021116c0, 9) == 0) {
        ((void (*)(char *, s32))ProcessGetPid)(s, len);
    } else if (strncmp(s, data_021116cc, 8) == 0) {
        ((void (*)(char *, s32))ProcessGetData)(s, len);
    } else if (strncmp(s, data_021116d8, 8) == 0) {
        ((void (*)(char *, s32))ProcessSetData)(s, len);
    }
}

s32 ProcessInBuffer(char *p, s32 len) {
    char *q;
    s32 total = len;
    q = FindFinal(p, len);
    while (len > 0 && q != 0) {
        s32 n;
        (*(char * *)&sXcodeKey_gstats) = sGameSpy3DKey_gstats;
        n = q - p;
        xcode_buf(p, n);
        ProcessStatement(p, n);
        len -= n + 7;
        p = q + 7;
        if (len > 0) {
            q = FindFinal(p, len);
        }
    }
    return total - len;
}

void CallReqCallback(s32 idx, s32 a, s32 b, s32 c, s32 e) {
    serverreq_t *ent;
    void *cb;
    if (idx < 0 || idx >= ArrayLength((*(State_020ac7c8 *)&sState_gstats).list)) {
        return;
    }
    ent = ArrayNth((*(State_020ac7c8 *)&sState_gstats).list, idx);
    cb = ent->callback;
    if (cb != 0) {
        switch (ent->reqtype) {
        case 0:
            ((Cb0_020ac7c8)cb)(ent->localid, ent->profileid, a, c, (s32)ent->instance);
            break;
        case 1:
            ((Cb1_020ac7c8)cb)(ent->localid, ent->profileid, ent->pdtype, ent->pdindex, a, b, c, e, (s32)ent->instance);
            break;
        case 2:
            ((Cb2_020ac7c8)cb)(ent->localid, ent->profileid, ent->pdtype, ent->pdindex, a, b, (s32)ent->instance);
            break;
        case 3:
            ((Cb3_020ac7c8)cb)(ent->localid, ent->profileid, a, (s32)ent->instance);
            break;
        }
    }
    ArrayDeleteAt((s32)(*(State_020ac7c8 *)&sState_gstats).list, idx);
}

void ClosePendingCallbacks(void) {
    s32 i;
    if ((*(W36GsState *)&sState_gstats).list != 0) {
        for (i = ArrayLength((*(W36GsState *)&sState_gstats).list) - 1; i >= 0; i--) {
            Key_020ac85c k = data_020fdfd4;
            {
                Key_020ac85c t = k;
                (*(char * *)&sXcodeKey_gstats) = sProjectAphexKey_gstats;
                xcode_buf(t.c, 0xf);
                ((void (*)(s32, s32, s32, const char *, s32))CallReqCallback)(i, 0, 0, t.c, 0);
            }
        }
        ArrayFree((*(W36GsState *)&sState_gstats).list);
        (*(W36GsState *)&sState_gstats).list = 0;
    }
}

s32 GetTeamIndex(s32 p0, s32 p1) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0xc);
    }
    if (v0 == 0) {
        return (s32)p1;
    }
    s32 t1 = ((s32 (*)())ArrayNth)(*(u32 *)((u8 *)v0 + 0x20));
    return *(u32 *)t1;
}

s32 GetPlayerIndex(s32 p0, s32 p1) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0xc);
    }
    if (v0 == 0) {
        return (s32)p1;
    }
    s32 t1 = ((s32 (*)())ArrayNth)(*(u32 *)((u8 *)v0 + 0x1c));
    return *(u32 *)t1;
}

s32 ServerOpInt(W36GsCtx *m, const char *name, Get_020ac918 cb, s32 dflt, s32 idx) {
    void *r;
    if (m == 0) {
        m = (*(W36GsState *)&sState_gstats).ctx;
    }
    if (m == 0) {
        r = &dflt;
    } else {
        r = cb(m->vars, name, &dflt);
        if (r == 0) {
            r = BucketNew(m->vars, name, 0, &dflt);
        }
    }
    return *(s32 *)r;
}

double ServerOpFloat(W36GsCtx *m, const char *name, Get_020ac95c cb, double dflt, s32 idx) {
    void *r;
    if (m == 0) {
        m = (*(W36GsState *)&sState_gstats).ctx;
    }
    if (m == 0) {
        r = &dflt;
    } else {
        r = cb(m->vars, name, &dflt);
        if (r == 0) {
            r = BucketNew(m->vars, name, 1, &dflt);
        }
    }
    return *(double *)r;
}

s32 ServerOpString(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 v0 = (s32)p0;
    if ((s32)p0 == 0) {
        v0 = *(u32 *)((u8 *)((u8 *)&sState_gstats) + 0xc);
    }
    if (v0 == 0) {
        return (s32)p3;
    }
    s32 t1 = ((s32 (*)())(s32)p2)(*(u32 *)((u8 *)v0 + 0xc), p1, p3);
    s32 v2 = t1;
    if (t1 == 0) {
        s32 t3 = (s32)BucketNew((W36VarMgr *)*(u32 *)((u8 *)v0 + 0xc), (const char *)p1, 2, (const void *)p3);
        v2 = t3;
    }
    return v2;
}

s32 TeamOpInt(W36GsCtx *m, const char *fmt, void *cb, s32 dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116e4, fmt, GetTeamIndex((s32)m, idx));
    return ServerOpInt(m, buf, cb, dflt, idx);
}

double TeamOpFloat(W36GsCtx *m, const char *fmt, void *cb, double dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116e4, fmt, GetTeamIndex((s32)m, idx));
    return ServerOpFloat(m, buf, cb, dflt, idx);
}

const char * TeamOpString(W36GsCtx *m, const char *fmt, void *cb, const char * dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116e4, fmt, GetTeamIndex((s32)m, idx));
    return ((const char * (*)(W36GsCtx *, const char *, void *, const char *, s32))ServerOpString)(m, buf, cb, dflt, idx);
}

s32 PlayerOpInt(W36GsCtx *m, const char *fmt, void *cb, s32 dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116ec, fmt, GetPlayerIndex((s32)m, idx));
    return ServerOpInt(m, buf, cb, dflt, idx);
}

double PlayerOpFloat(W36GsCtx *m, const char *fmt, void *cb, double dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116ec, fmt, GetPlayerIndex((s32)m, idx));
    return ServerOpFloat(m, buf, cb, dflt, idx);
}

const char * PlayerOpString(W36GsCtx *m, const char *fmt, void *cb, const char * dflt, s32 idx) {
    char buf[0x40];
    OS_SPrintf(buf, data_021116ec, fmt, GetPlayerIndex((s32)m, idx));
    return ((const char * (*)(W36GsCtx *, const char *, void *, const char *, s32))ServerOpString)(m, buf, cb, dflt, idx);
}

#pragma thumb reset

