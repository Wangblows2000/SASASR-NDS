// cc: 2.0/sp2
#include <nitro/types.h>
#include "base.h"

typedef struct AossRequest AossRequest;
typedef struct AossResultPsk AossResultPsk;
typedef struct AossResultWep128 AossResultWep128;
typedef struct AossResultWep64 AossResultWep64;
typedef struct AossSettings AossSettings;
typedef struct AossTimeVal AossTimeVal;
typedef struct SOCSockAddrIn SOCSockAddrIn;
typedef struct W233Cfg W233Cfg;
typedef struct W233Ctx W233Ctx;
typedef struct W233Ctx2 W233Ctx2;
typedef struct W233Pair W233Pair;

struct AossResultWep64 {
    /* 000 */ u8 key[4][6];
    /* 018 */ char ssid [0x21];
};

struct AossResultWep128 {
    /* 000 */ u8 key[4][0xe];
    /* 038 */ char ssid [0x21];
};

struct AossResultPsk {
    /* 000 */ char key [0x40];
    /* 040 */ char ssid [0x21];
};

struct AossSettings {
    /* 000 */ AossResultWep64 wep64;
    /* 039 */ AossResultWep128 wep128;
    /* 092 */ AossResultPsk psk[2];  /* AOSS_SECURITY_PSK_A, _B */
};

struct AossRequest {
    /* 000 */ u16 securityTypes;  /* in: wanted types (AossSecurityType), out: received types */
    /* 002 */ u8 nameRecordType;  /* 50h; type of the client name record */
    /* 003 */ u8 pad_3;
    /* 004 */ u16 nameLength;  /* 1..100h with the terminating zero; "NINTENDO-DS" is 0ch */
    /* 006 */ char name [0x100];  /* last used byte must be 0 */
    /* 106 */ s16 joinTries;  /* scan and connect attempts, -1 = 10, 0 is refused */
    /* 108 */ s16 joinWait;  /* ms between them, -1 = 100 */
    /* 10a */ s16 replyTries;  /* unanswered requests allowed, -1 = 10, 0 is refused */
    /* 10c */ s16 replyWait;  /* ms between them, -1 = 100 */
    /* 10e */ s16 replyTimeout;  /* ms for one reply, -1 = 2000 */
    /* 110 */ u8 macAddress[6];  /* OS_GetMacAddress */
    /* 116 */ u8 result;  /* AossResult */
    /* 117 */ AossSettings settings;
    /* 26b */ u8 pad_26b;
};

struct AossTimeVal {
    /* 000 */ s32 seconds;  /* 4 */
    /* 004 */ s32 microseconds;
};

struct SOCSockAddrIn {
    /* 000 */ u8 len;
    /* 001 */ u8 family;  /* 2 = internet */
    /* 002 */ u16 port;  /* network byte order */
    /* 004 */ u32 addr;  /* network byte order */
};

struct W233Ctx {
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
};

struct W233Ctx2 {
    u8 pad[0x1c];
    s8 f1c;
};

struct W233Cfg {
    u32 f0;
    u32 pad[3];
    u32 f10;
};

struct W233Pair {
    s16 v[2];
};

#pragma thumb on
#pragma opt_loop_invariants off

extern const W233Pair data_020fac30;
extern W233Ctx sAossState;
extern W233Ctx2 data_0211dd94;
extern s32 sAossConnectionState;

void AOSS_MemSet(void *p, s32 v, s32 n);
void AOSS_InitState(AossRequest *o);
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
s32 AOSS_ExportSettings(AossRequest *o);

s32 AOSS_RunProtocol(AossRequest *o) {
    u8 xb0[0x18];
    u8 x74[0x3c];
    W233Cfg x60;
    W233Pair p = data_020fac30;
    s16 q[2] = {0, 0};
    s32 opt;
    s32 count;
    SOCSockAddrIn from;
    s32 fromlen;
    u8 fds[8];
    AossTimeVal tv;
    SOCSockAddrIn sa;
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
    p.v[0] = o->joinTries;
    if (p.v[0] == -1) {
        p.v[0] = 10;
    }
    q[0] = o->replyTries;
    if (q[0] == -1) {
        q[0] = 10;
    }
    p.v[1] = o->joinWait;
    if (p.v[1] == -1) {
        p.v[1] = 100;
    }
    q[1] = o->replyWait;
    if (q[1] == -1) {
        q[1] = 100;
    }
    timeout = o->replyTimeout;
    if (timeout == -1) {
        timeout = 2000;
    }
    AOSS_InitState(o);
    if ((sAossState.f2c & 1) != 1) {
        AOSS_SetError(0x13);
        o->result = 15;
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
            o->result = 15;
            AOSS_FreeWlanInfo();
            return -1;
        }
        r = AOSS_CheckApList(sAossState.f4);
        if (r == 4) {
            o->result = 2;
            AOSS_FreeWlanInfo();
            return -1;
        }
        if (r == 0) {
            break;
        }
        if (i >= tries) {
            o->result = 1;
            AOSS_FreeWlanInfo();
            return -1;
        }
        AOSS_Sleep(wait);
        i++;
    }
    AOSS_SetProgress(1);
    AOSS_MemSet(x74, 0, 0x3c);
    if (AOSS_InitApConfig(x74) != 0) {
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if ((sAossState.fc = AOSS_Alloc(0x58)) == 0) {
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_MemSet(sAossState.fc, 0, 0x58);
    n = p.v[0];
    for (i = 0; i < n; i++) {
        r = AOSS_Connect(x74, sAossState.fc);
        if (r == -1) {
            o->result = 15;
            AOSS_FreeWlanInfo();
            return -1;
        }
        if (r == 0) if (r != 0 || *sAossState.fc == 1) {
            break;
        }
        AOSS_Sleep(wait);
    }
    if (i == p.v[0]) {
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (AOSS_StartNetwork(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        AOSS_SetError(0xc);
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_FreeWlanInfo();
    AOSS_MakePacketIds(3, xb0, o->macAddress);
    if ((sAossConnectionState = AOSS_Socket(2, 2, 0)) < 0) {
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (AOSS_SetSockOpt(sAossConnectionState, 0xffff, 1, &opt, 4) < 0) {
        AOSS_SetError(0xb);
        o->result = 15;
        AOSS_FreeWlanInfo();
        return -1;
    }
    AOSS_MemSet(&sa, 0, 8);
    sa.family = 2;
    sa.addr = AOSS_HToNl(0xc0a80b65);
    sa.port = AOSS_HToNs(0x5790);
    if (AOSS_Bind(sAossConnectionState, &sa, 8) < 0) {
        o->result = 15;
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
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if ((sAossState.f4 = AOSS_Alloc(0x58)) == 0) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                for (;;) {
                    if (sAossState.f4 != 0) {
                        AOSS_Free(sAossState.f4);
                        sAossState.f4 = 0;
                    }
                    if ((r28 = AOSS_ScanAccessPoints(&sAossState.f4)) == -1) {
                        o->result = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    r = AOSS_CheckApList(sAossState.f4);
                    if (r == 4) {
                        o->result = 2;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) {
                        break;
                    }
                    if (i >= p.v[0]) {
                        o->result = 1;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    AOSS_Sleep(wait);
                    i++;
                }
                if (r28 == -1) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if ((sAossState.fc = AOSS_Alloc(0x58)) == 0) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(sAossState.fc, 0, 0x58);
                for (i = 0; i < p.v[0]; i++) {
                    r = AOSS_Connect(x74, sAossState.fc);
                    if (r == -1) {
                        o->result = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) if (r != 0 || *sAossState.fc == 1) {
                        break;
                    }
                    AOSS_Sleep(wait);
                }
                if (i == p.v[0]) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                addr = AOSS_GetNextHostAddress(sAossState.f34, sAossState.f38);
                if (AOSS_StartNetwork(addr, sAossState.f38, addr) != 0) {
                    AOSS_SetError(0xc);
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                data_0211dd94.f1c = 1;
                AOSS_FreeWlanInfo();
                if ((sAossConnectionState = AOSS_Socket(2, 2, 0)) < 0) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if (AOSS_SetSockOpt(sAossConnectionState, 0xffff, 1, &opt, 4) < 0) {
                    AOSS_SetError(0xb);
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(&sa, 0, 8);
                sa.family = 2;
                sa.addr = AOSS_HToNl(addr);
                sa.port = AOSS_HToNs(0x5790);
                if (AOSS_Bind(sAossConnectionState, &sa, 8) < 0) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
            }
            if (AOSS_SendRequest(state, &x60, xb0, sAossConnectionState) == -1) {
                AOSS_SetError(state + 0x1000);
                o->result = 15;
                AOSS_FreeWlanInfo();
                return -1;
            }
            AOSS_MemSet(buf, 0, 0x5f8);
            AOSS_FdZero(fds);
            AOSS_FdSet(sAossConnectionState, fds);
            tv.seconds = sec;
            tv.microseconds = usec;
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
                    o->result = 15;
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
                        o->result = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    r = AOSS_CheckApList(sAossState.f4);
                    if (r == 4) {
                        o->result = 2;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) {
                        break;
                    }
                    if (i >= tries) {
                        o->result = 1;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    AOSS_Sleep(wait);
                    i++;
                }
                if ((sAossState.fc = AOSS_Alloc(0x58)) == 0) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(sAossState.fc, 0, 0x58);
                n = p.v[0];
                for (i = 0; i < n; i++) {
                    r = AOSS_Connect(x74, sAossState.fc);
                    if (r == -1) {
                        o->result = 15;
                        AOSS_FreeWlanInfo();
                        return -1;
                    }
                    if (r == 0) if (r != 0 || *sAossState.fc == 1) {
                        break;
                    }
                    AOSS_Sleep(wait);
                }
                if (i == p.v[0]) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if (AOSS_StartNetwork(addr, sAossState.f38, addr) != 0) {
                    AOSS_SetError(0xc);
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_FreeWlanInfo();
                if ((sAossConnectionState = AOSS_Socket(2, 2, 0)) < 0) {
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                if (AOSS_SetSockOpt(sAossConnectionState, 0xffff, 1, &opt, 4) < 0) {
                    AOSS_SetError(0xb);
                    o->result = 15;
                    AOSS_FreeWlanInfo();
                    return -1;
                }
                AOSS_MemSet(&sa, 0, 8);
                sa.family = 2;
                sa.addr = AOSS_HToNl(addr);
                sa.port = AOSS_HToNs(0x5790);
                if (AOSS_Bind(sAossConnectionState, &sa, 8) < 0) {
                    o->result = 15;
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
        o->result = 15;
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
        o->result = e;
        AOSS_FreeWlanInfo();
        return -1;
    }
    if (AOSS_ExportSettings(o) != 0) {
        o->result = 6;
        AOSS_FreeWlanInfo();
        return -1;
    }
    return 0;
}

#pragma thumb reset
