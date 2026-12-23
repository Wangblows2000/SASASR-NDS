// cc: 2.0/sp2
#include <nitro/types.h>

#pragma thumb on
#pragma opt_loop_invariants off

typedef struct {
    u8 pad0[0x106];
    s16 f106;       /* 0x106 */
    s16 f108;       /* 0x108 */
    s16 f10a;       /* 0x10a */
    s16 f10c;       /* 0x10c */
    s16 f10e;       /* 0x10e */
    u8 f110[6];     /* 0x110 */
    u8 err;         /* 0x116 */
} W233Req;

typedef struct {
    u32 f0;
    void *f4;
    u32 f8;
    s32 *fc;
    u32 f10;
    u32 *f14;
    u8 pad18[0x14];
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
} W233Ctx;

typedef struct {
    u8 pad[0x1c];
    s8 f1c;
} W233Ctx2;

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} W233SockAddr;

typedef struct {
    s32 s;
    s32 us;
} W233TimeVal;

typedef struct {
    u32 f0;
    u32 pad[3];
    u32 f10;
} W233Cfg;

typedef struct {
    s16 v[2];
} W233Pair;

extern const W233Pair data_020fac30;
extern W233Ctx sAossState;
extern W233Ctx2 data_0211dd94;
extern s32 sAossConnectionState;

void AOSS_MemSet(void *p, s32 v, s32 n);
void AOSS_InitState(W233Req *o);
void AOSS_SetError(s32 e);
void AOSS_FreeWlanInfo(void);
void AOSS_SetProgress(s32 v);
void AOSS_Free(void *p);
s32 AOSS_ScanAccessPoints(void *p);
s32 AOSS_CheckApList(void *p);
void AOSS_Sleep(s32 ms);
s32 AOSS_InitApConfig(void *p);
void *AOSS_Alloc(s32 n);
s32 AOSS_Connect(void *p, void *q);
s32 AOSS_StartNetwork(u32 a, u32 m, u32 g);
void AOSS_MakePacketIds(s32 v, void *p, void *q);
s32 AOSS_Socket(s32 a, s32 b, s32 c);
s32 AOSS_SetSockOpt(s32 s, s32 l, s32 o, void *v, s32 n);
u32 AOSS_HToNl(u32 v);
u16 AOSS_HToNs(u16 v);
s32 AOSS_Bind(s32 s, void *a, s32 n);
void AOSS_CloseSocket(s32 s);
s32 AOSS_StopNetwork(void);
s32 AOSS_GetNextHostAddress(u32 a, u32 b);
s32 AOSS_SendRequest(s32 st, void *a, void *b, s32 s);
void AOSS_FdZero(void *p);
void AOSS_FdSet(s32 s, void *p);
s32 AOSS_Select(s32 n, void *r, void *w, void *e, void *tv);
s32 AOSS_RecvFrom(s32 s, void *b, s32 n, s32 f, void *from, s32 *fromlen);
u32 AOSS_NToHs(u16 v);
s32 AOSS_HandlePacket(s32 st, u32 *buf, s32 *cnt, void *p, s32 s);
s32 AOSS_GetError(void);
s32 AOSS_ExportSettings(W233Req *o);

s32 AOSS_RunProtocol(W233Req *o) {
    u8 xb0[0x18];
    u8 x74[0x3c];
    W233Cfg x60;
    W233Pair p = data_020fac30;
    s16 q[2] = {0, 0};
    s32 opt;
    s32 count;
    W233SockAddr from;
    s32 fromlen;
    u8 fds[8];
    W233TimeVal tv;
    W233SockAddr sa;
    s32 state;
    s32 res;
    u32 addr;
    u32 *buf;
    s32 sec;
    s32 usec;
    s32 timeout;
    s32 r28;
    s32 r;
    s32 ret;
    s16 i;
    s16 n;
    s16 wait;
    s16 tries;
    u16 len;

    state = 0;
    opt = 1;
    count = 0;
    addr = 0;
    AOSS_MemSet(xb0, 0, 0x18);
    p.v[0] = o->f106;
    if (p.v[0] == -1) {
        p.v[0] = 10;
    }
    q[0] = o->f10a;
    if (q[0] == -1) {
        q[0] = 10;
    }
    p.v[1] = o->f108;
    if (p.v[1] == -1) {
        p.v[1] = 100;
    }
    q[1] = o->f10c;
    if (q[1] == -1) {
        q[1] = 100;
    }
    timeout = o->f10e;
    if (timeout == -1) {
        timeout = 2000;
    }
    AOSS_InitState(o);
    if ((sAossState.f2c & 1) != 1) {
        AOSS_SetError(0x13);
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    i = 0;
    AOSS_SetProgress(i);
    wait = p.v[1];
    tries = p.v[0];
    for (;;) {
        if (sAossState.f4 != 0) {
            AOSS_Free(sAossState.f4);
            sAossState.f4 = 0;
        }
        if (AOSS_ScanAccessPoints(&sAossState.f4) == -1) {
            o->err = 15;
            AOSS_FreeWlanInfo();
            return -1;
        }
        r = AOSS_CheckApList(sAossState.f4);
        if (r == 4) {
            o->err = 2;
            AOSS_FreeWlanInfo();
            return -1;
        }
        if (r == 0) {
            break;
        }
        if (i >= tries) {
            o->err = 1;
            AOSS_FreeWlanInfo();
            return -1;
        }
        AOSS_Sleep(wait);
        i++;
    }
    AOSS_SetProgress(1);
    AOSS_MemSet(x74, 0, 0x3c);
    if (AOSS_InitApConfig(x74) != 0) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if ((sAossState.fc = AOSS_Alloc(0x58)) == 0) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_MemSet(sAossState.fc, 0, 0x58);
    n = p.v[0];
    for (i = 0; i < n; i++) {
        r = AOSS_Connect(x74, sAossState.fc);
        if (r == -1) {
            o->err = 15;
            AOSS_FreeWlanInfo();
            return -1;
        }
        if (r == 0) if (r != 0 || *sAossState.fc == 1) {
            break;
        }
        AOSS_Sleep(wait);
    }
    if (i == p.v[0]) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (AOSS_StartNetwork(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        AOSS_SetError(0xc);
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_FreeWlanInfo();
    AOSS_MakePacketIds(3, xb0, o->f110);
    if ((sAossConnectionState = AOSS_Socket(2, 2, 0)) < 0) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (AOSS_SetSockOpt(sAossConnectionState, 0xffff, 1, &opt, 4) < 0) {
        AOSS_SetError(0xb);
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_MemSet(&sa, 0, 8);
    sa.family = 2;
    sa.addr = AOSS_HToNl(0xc0a80b65);
    sa.port = AOSS_HToNs(0x5790);
    if (AOSS_Bind(sAossConnectionState, &sa, 8) < 0) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    for (;;) {
        buf = sAossState.f14;
        AOSS_MemSet(&x60, 0, 0x14);
        x60.f10 = 0xc0a80b65;
        x60.f0 = 0xc0a80b01;
        sec = timeout / 1000;
        usec = timeout % 1000 * 1000;
        for (;;) {
            if (state == 1 && data_0211dd94.f1c != 1) {
                if (sAossConnectionState != -1) {
                    AOSS_CloseSocket(sAossConnectionState);
                }
                sAossConnectionState = -1;
                if (AOSS_StopNetwork() != 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if ((sAossState.f4 = AOSS_Alloc(0x58)) == 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                for (;;) {
                    if (sAossState.f4 != 0) {
                        AOSS_Free(sAossState.f4);
                        sAossState.f4 = 0;
                    }
                    if ((r28 = AOSS_ScanAccessPoints(&sAossState.f4)) == -1) {
                        o->err = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    r = AOSS_CheckApList(sAossState.f4);
                    if (r == 4) {
                        o->err = 2;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) {
                        break;
                    }
                    if (i >= p.v[0]) {
                        o->err = 1;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    AOSS_Sleep(wait);
                    i++;
                }
                if (r28 == -1) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if ((sAossState.fc = AOSS_Alloc(0x58)) == 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(sAossState.fc, 0, 0x58);
                for (i = 0; i < p.v[0]; i++) {
                    r = AOSS_Connect(x74, sAossState.fc);
                    if (r == -1) {
                        o->err = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) if (r != 0 || *sAossState.fc == 1) {
                        break;
                    }
                    AOSS_Sleep(wait);
                }
                if (i == p.v[0]) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                addr = AOSS_GetNextHostAddress(sAossState.f34, sAossState.f38);
                if (AOSS_StartNetwork(addr, sAossState.f38, addr) != 0) {
                    AOSS_SetError(0xc);
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                data_0211dd94.f1c = 1;
                AOSS_FreeWlanInfo();
                if ((sAossConnectionState = AOSS_Socket(2, 2, 0)) < 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if (AOSS_SetSockOpt(sAossConnectionState, 0xffff, 1, &opt, 4) < 0) {
                    AOSS_SetError(0xb);
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(&sa, 0, 8);
                sa.family = 2;
                sa.addr = AOSS_HToNl(addr);
                sa.port = AOSS_HToNs(0x5790);
                if (AOSS_Bind(sAossConnectionState, &sa, 8) < 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
            }
            if (AOSS_SendRequest(state, &x60, xb0, sAossConnectionState) == -1) {
                AOSS_SetError(state + 0x1000);
                o->err = 15;
                AOSS_FreeWlanInfo();
                return -1;
            }
            AOSS_MemSet(buf, 0, 0x5f8);
            AOSS_FdZero(fds);
            AOSS_FdSet(sAossConnectionState, fds);
            tv.s = sec;
            tv.us = usec;
            if (AOSS_Select(sAossConnectionState + 1, fds, 0, 0, &tv) > 0) {
                break;
            }
            if (++count > q[0]) {
                if (state == 0) {
                    AOSS_SetError(0xf);
                } else if (state == 1) {
                    AOSS_SetError(0x10);
                } else {
                    AOSS_SetError(0x11);
                }
                ret = -1;
                goto end;
            }
            AOSS_Sleep(q[1]);
        }
        fromlen = 8;
        len = AOSS_RecvFrom(sAossConnectionState, buf + 3, 0x5dc, 0, &from, &fromlen);
        buf[0] = sAossConnectionState;
        buf[1] = AOSS_NToHs(len);
        res = AOSS_HandlePacket(state, buf, &count, xb0, sAossConnectionState);
        if (res == 100) {
            ret = 0;
            goto end;
        }
        ret = -1;
        if (res == -1) {
            goto end;
        }
        if (state != res) {
            if (res == 2) {
                if (sAossConnectionState != -1) {
                    AOSS_CloseSocket(sAossConnectionState);
                }
                sAossConnectionState = -1;
                if (AOSS_StopNetwork() != 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                i = 0;
                AOSS_SetProgress(4);
                tries = p.v[0];
                for (;;) {
                    if (sAossState.f4 != 0) {
                        AOSS_Free(sAossState.f4);
                        sAossState.f4 = 0;
                    }
                    if (AOSS_ScanAccessPoints(&sAossState.f4) == -1) {
                        o->err = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    r = AOSS_CheckApList(sAossState.f4);
                    if (r == 4) {
                        o->err = 2;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) {
                        break;
                    }
                    if (i >= tries) {
                        o->err = 1;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    AOSS_Sleep(wait);
                    i++;
                }
                if ((sAossState.fc = AOSS_Alloc(0x58)) == 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(sAossState.fc, 0, 0x58);
                n = p.v[0];
                for (i = 0; i < n; i++) {
                    r = AOSS_Connect(x74, sAossState.fc);
                    if (r == -1) {
                        o->err = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) if (r != 0 || *sAossState.fc == 1) {
                        break;
                    }
                    AOSS_Sleep(wait);
                }
                if (i == p.v[0]) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if (AOSS_StartNetwork(addr, sAossState.f38, addr) != 0) {
                    AOSS_SetError(0xc);
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_FreeWlanInfo();
                if ((sAossConnectionState = AOSS_Socket(2, 2, 0)) < 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if (AOSS_SetSockOpt(sAossConnectionState, 0xffff, 1, &opt, 4) < 0) {
                    AOSS_SetError(0xb);
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(&sa, 0, 8);
                sa.family = 2;
                sa.addr = AOSS_HToNl(addr);
                sa.port = AOSS_HToNs(0x5790);
                if (AOSS_Bind(sAossConnectionState, &sa, 8) < 0) {
                    o->err = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
            }
            state = res;
            continue;
        }
        state = res;
        if (count > q[0]) {
            if (res == 0) {
                AOSS_SetError(0xf);
            } else if (res == 1) {
                AOSS_SetError(0x10);
            } else {
                AOSS_SetError(0x11);
            }
            ret = -1;
            goto end;
        }
        AOSS_Sleep(q[1]);
    }
end:
    if (sAossConnectionState != -1) {
        AOSS_CloseSocket(sAossConnectionState);
    }
    sAossConnectionState = -1;
    if (AOSS_StopNetwork() != 0) {
        o->err = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (ret != 0) {
        u8 e;
        switch (AOSS_GetError()) {
        case 15:
            e = 3;
            break;
        case 16:
            e = 4;
            break;
        case 17:
            e = 5;
            break;
        case 20:
            e = 7;
            break;
        case 21:
            e = 8;
            break;
        default:
            e = 15;
            break;
        }
        o->err = e;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (AOSS_ExportSettings(o) != 0) {
        o->err = 6;
        AOSS_FreeWlanInfo();
        return -1;
    }
    return 0;
}

#pragma thumb reset
