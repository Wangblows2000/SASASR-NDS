#include <nitro/types.h>
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/ssl/ssl.h"

typedef struct UnkCtx_020bbbcc UnkCtx_020bbbcc;
typedef struct UnkStruct_02121dd8_bc184 UnkStruct_02121dd8_bc184;
typedef struct UnkStruct_02129724_CPS_SocGetLength UnkStruct_02129724_CPS_SocGetLength;
typedef struct UnkStruct_02129724_CPS_SocWrite UnkStruct_02129724_CPS_SocWrite;
typedef struct UnkStruct_02129724_CPS_TcpClose UnkStruct_02129724_CPS_TcpClose;
typedef struct UnkStruct_02129724_CPSi_SocWrite2 UnkStruct_02129724_CPSi_SocWrite2;
typedef struct UnkStruct_02129724_send_delayed_acks UnkStruct_02129724_send_delayed_acks;
typedef struct UnkSys_020bbbcc UnkSys_020bbbcc;
typedef struct W41Sock_CPS_SocGetLength W41Sock_CPS_SocGetLength;
typedef struct W41Sock_CPS_SocWrite W41Sock_CPS_SocWrite;
typedef struct W41Sock_CPS_TcpClose W41Sock_CPS_TcpClose;
typedef struct W41Sock_CPSi_SocWrite2 W41Sock_CPSi_SocWrite2;
typedef struct W41Sock_scavenger W41Sock_scavenger;
typedef struct W41Sock_send_delayed_acks W41Sock_send_delayed_acks;

struct W41Sock_CPS_SocGetLength {
    u8 pad[0x68];
    struct W41Sock_CPS_SocGetLength *next; /* 0x68 */
    u8 pad2[0x38];
    CPSSoc *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_CPS_SocGetLength { u8 pad[4]; W41Sock_CPS_SocGetLength *cur; };

struct W41Sock_CPS_SocWrite {
    u8 pad[0x68];
    struct W41Sock_CPS_SocWrite *next; /* 0x68 */
    u8 pad2[0x38];
    W41Pcb *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_CPS_SocWrite { u8 pad[4]; W41Sock_CPS_SocWrite *cur; };

struct W41Sock_CPS_TcpClose {
    u8 pad[0x68];
    struct W41Sock_CPS_TcpClose *next; /* 0x68 */
    u8 pad2[0x38];
    W41Pcb *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_CPS_TcpClose { u8 pad[4]; W41Sock_CPS_TcpClose *cur; };

struct W41Sock_CPSi_SocWrite2 {
    u8 pad[0x68];
    struct W41Sock_CPSi_SocWrite2 *next; /* 0x68 */
    u8 pad2[0x38];
    CPSSoc *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_CPSi_SocWrite2 { u8 pad[4]; W41Sock_CPSi_SocWrite2 *cur; };

struct UnkStruct_02121dd8_bc184 {
    u8 pad0[0xc];
    u32 flags;               /* 0x0c */
    u32 mask;                /* 0x10 */
    u8 pad14[4];
    s32 (*poll)(void);       /* 0x18 */
    u32 server;              /* 0x1c */
    u8 pad20[0xc];
    u32 gw;                  /* 0x2c */
    u8 pad30[8];
    u32 offer;               /* 0x38 */
    u32 lease;               /* 0x3c */
    u8 pad40[0x10];
    u32 ip;                  /* 0x50 */
    u8 pad54[0x1c];
    u32 dns1;                /* 0x70 */
    u32 dns2;                /* 0x74 */
};

struct W41Sock_scavenger {
    u8 pad[0x68];
    struct W41Sock_scavenger *next; /* 0x68 */
    u8 pad2[0x38];
    W41Pcb *pcb;          /* 0xa4 */
};

struct UnkCtx_020bbbcc {
    u8 pad0[0xc];
    u32 flags;               /* 0x0c */
    u8 pad10[8];
    s32 (*poll)(void);       /* 0x18 */
    u8 pad1c[0x10];
    u32 f2c;                 /* 0x2c */
    u8 pad30[4];
    void (*tick)(void);      /* 0x34 */
    u8 pad38[0xc];
    void (*release)(void *); /* 0x44 */
    s32 (*check)(void);      /* 0x48 */
    s32 state;               /* 0x4c */
    u8 pad50[8];
    s32 quit;                /* 0x58 */
};

struct UnkSys_020bbbcc { u8 pad[8]; W41Sock_scavenger *list; };

struct W41Sock_send_delayed_acks {
    u8 pad[0x68];
    struct W41Sock_send_delayed_acks *next; /* 0x68 */
    u8 pad2[0x38];
    CPSSoc *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_send_delayed_acks { u8 pad[8]; W41Sock_send_delayed_acks *list; };

#pragma thumb on

void CPS_SocUse(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4);
    s32 t1 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t1 != 0) {
        *(u32 *)t1 = t0;
        *(u8 *)((u8 *)t1 + 0x8) = 0;
        *(u32 *)((u8 *)t1 + 0x50) = 0;
        MI_CpuFill8((void *)(t1 + 0x70), 0, 0x30);
        *(u32 *)((u8 *)t1 + 0x6c) = 0;
        *(u32 *)((u8 *)t1 + 0x44) = 0;
        *(u8 *)(t1 + 0x33) = 0;
    }
}

void CPS_SocRelease(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u32 *)t0 = 0;
    }
}

void CPS_SocDup(s32 p0) {
    *(u32 *)((u8 *)p0 + 0xa4) = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
}

void CPS_SetUdpCallback(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x44) = p0;
    }
}

#pragma thumb reset

#define W41_SWAP16(x) ((u16)(((x) >> 8) | ((x) << 8)))
#define W41_IPADDR(p, off) (((u32)W41_SWAP16(*(u16 *)((u8 *)(p) + (off))) << 16) | W41_SWAP16(*(u16 *)((u8 *)(p) + (off) + 2)))

#pragma thumb on

BOOL CPSi_TcpConnectRaw(CPSSoc *c) {
    u32 iss = get_seqno();
    u32 i;
    s32 en;
    for (i = 0; i < 3; i++) {
        c->sendNext = iss;
        c->state = 2;
        c->stateTime = (u32)(OS_GetTick() >> 16);
        tcp_send_handshake(c, 2);
        en = OS_DisableInterrupts();
        if (c->state == 2 && wfailed.ip != 0) {
            c->waitReason = 1;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(en);
        if (c->state == 4) return FALSE;
        if (wfailed.ip == 0) break;
    }
    return TRUE;
}

s32 CPS_TcpConnect(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x9);
        if (t1 != 0) {
            s32 t2 = ((s32 (*)())CPSi_SslConnect)(t0, t1);
            return t2;
        }
        s32 t3 = ((s32 (*)())CPSi_TcpConnectRaw)();
        return t3;
    }
    return 1;
}

void CPSi_TcpShutdownRaw(u8 *p0) {
    OS_YieldThread();
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u8 *)((u8 *)p0 + 0x8);
    if ((u32)((u32)((*(u8 *)((u8 *)p0 + 0x8) + 0xfd) << 0x18) >> 0x18) <= (u32)1) {
        *(u8 *)((u8 *)p0 + 0x8) = 7;
        ((s32 (*)())OS_RestoreInterrupts)(t0, 7, t1);
        tck_send_finack((s32)p0);
        return;
    }
    if (t1 != 0) {
        ((s32 (*)())OS_RestoreInterrupts)();
        tck_send_ack((CPSSoc *)p0, 2);
        return;
    }
    ((s32 (*)())OS_RestoreInterrupts)();
}

void CPS_TcpShutdown(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)t0 + 0x9) != 0) {
            CPSi_SslShutdown((CPSSoc *)t0);
        }
        CPSi_TcpShutdownRaw((u8 *)t0);
    }
}

void CPS_TcpClose(void) {
    W41Pcb *c = (*(UnkStruct_02129724_CPS_TcpClose *)&OSi_ThreadInfo).cur->pcb;
    u32 t;
    if (c == 0) return;
    if (c->pad9 != 0) CPSi_SslClose((u8 *)c);
    t = (u32)(OS_GetTick() >> 16);
    while (wfailed.poll() != 0 && c->type != 0 && (s32)((u32)(OS_GetTick() >> 16) - t) < 0x27) {
        OS_YieldThread__();
    }
    c->type = 0;
}

u8 *udp_read_raw(u32 *out, W41Pcb *c) {
    s32 en = OS_DisableInterrupts();
    u32 n;
    while ((n = c->got) == 0) {
        c->state = 3;
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(en);
    *out = n;
    return c->buf;
}

u8 *CPSi_TcpReadRaw(u32 *out, CPSSoc *c) {
    s32 en;
    if (c->state == 4) tck_send_ack(c, 1);
    if (c->recvLength == 0 && c->state == 4) {
        en = OS_DisableInterrupts();
        while (c->recvLength == 0 && c->state == 4) {
            c->waitReason = 2;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(en);
    } else {
        OS_YieldThread();
    }
    if ((*out = c->recvLength) != 0) return c->recvBuffer;
    return 0;
}

s32 CPS_SocRead(u8 *p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = ((u32)((*(u8 *)((u8 *)t0 + 0x8) + 0xf6) << 0x18) >> 0x18);
        if ((u32)t1 <= (u32)1) {
            s32 t2 = ((s32 (*)())udp_read_raw)(p0, t0, t1);
            return t2;
        }
        s32 t3 = *(u8 *)((u8 *)t0 + 0x9);
        if (t3 != 0) {
            s32 t4 = ((s32 (*)())CPSi_SslRead)(p0, t0, t3);
            return t4;
        }
        s32 t5 = ((s32 (*)())CPSi_TcpReadRaw)();
        return t5;
    }
    *(u32 *)p0 = 0;
    return 0;
}

void CPSi_SocConsumeRaw(u32 n, CPSSoc *s) {
    u32 e = OS_DisableInterrupts();
    u32 cnt = s->recvLength;
    BOOL full = FALSE;
    u32 first;
    if (cnt == s->recvBufferSize && n != 0) full = TRUE;
    if (n >= cnt) {
        s->recvLength = 0;
    } else {
        s->recvLength = cnt - n;
        ((void (*)(const void *, void *, u32))MI_CpuMove)(s->recvBuffer + n, s->recvBuffer, cnt - n);
    }
    first = s->sack[0].start;
    if (first != 0) {
        u32 d = cnt - s->recvLength;
        if (d != 0) {
            int i;
            for (i = 0; i < 4 && s->sack[i].start != 0; i++) {
            }
            if (first > d) {
                u8 *p;
                i--;
                p = s->recvBuffer + first;
                ((void (*)(const void *, void *, u32))MI_CpuMove)(p, p - d, s->sack[i].start + s->sack[i].length - first);
                for (i = 0; i < 4 && s->sack[i].start != 0; i++) {
                    s->sack[i].start -= d;
                }
            } else {
                MI_CpuFill8(s->sack, 0, 0x30);
                OS_Terminate();
            }
        }
    }
    OS_RestoreInterrupts(e);
    if (s->state != 10 && s->state != 11 && (s->recvLength == 0 || full)) {
        tck_send_ack(s, 0);
    }
}

void CPS_SocConsume(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x9);
        if (t1 != 0) {
            ((s32 (*)())CPSi_SslConsume)(p0, t0, t1);
            return;
        }
        ((s32 (*)())CPSi_SocConsumeRaw)();
    }
}

u32 tcp_write_do(u8 *data, u32 len, CPSSoc *c, s32 flag) {
    u32 wnd;
    u32 n;
    u32 last;
    u32 cnt;
    u32 cur;
    if (flag != 0) wnd = 1;
    else wnd = c->peerWindow;
    last = c->ackSegments;
    cnt = last * 2 + 4;
    while (len != 0 && c->state == 4) {
        n = c->peerMss;
        if (n >= wnd) n = wnd;
        if (wfailed.mtu < n) n = wfailed.mtu;
        if (flag == 0) n &= ~1;
        if (len < n) n = len;
        cur = c->ackSegments;
        cnt += cur - last;
        last = cur;
        if (cnt-- == 0) n = 0;
        if (n == 0) break;
        n = send_tcp(data, n, c, 0x18);
        OS_YieldThread();
        wnd -= n;
        data += n;
        len -= n;
    }
    return n;
}

u32 tcp_write_do2(u8 *d1, u32 l1, u8 *d2, u32 l2, CPSSoc *c, s32 flag) {
    u32 r = tcp_write_do(d1, l1, c, flag);
    if (r != 0 && l2 != 0) r = tcp_write_do(d2, l2, c, 0);
    return r;
}

#define TICK16() ((u32)(OS_GetTick() >> 16))

u32 CPSi_TcpWrite2Raw(u8 *d1, u32 l1, u8 *d2, u32 l2, CPSSoc *c) {
    u32 total;
    s32 flag;
    u32 base;
    u32 t0;
    u32 t;
    u32 n;
    total = 0;
    c->ackSegments = 0;
    flag = 0;
    t0 = TICK16();
    while (wfailed.poll() != 0 && l1 != 0 && c->state == 4 && (s32)(TICK16() - t0) < 0x9f) {
        base = c->sendNext;
        tcp_write_do2(d1, l1, d2, l2, c, flag);
        t = TICK16();
        do {
            OS_YieldThread__();
        } while (wfailed.poll() != 0 && c->state == 4 && c->sendNext != c->sendAcked &&
                 (s32)(TICK16() - t) < 0xf && (flag == 0 || c->peerWindow == 0));
        n = c->sendAcked - base;
        if (n > c->sendNext - base) n = 0;
        total += n;
        if (n != 0) t0 = TICK16();
        c->sendNext = c->sendAcked;
        if (c->state == 4 && c->peerWindow == 0 && n == 0) {
            if (flag == 0) {
                t = TICK16();
                while (wfailed.poll() != 0 && (s32)(TICK16() - t) < 0xf) {
                    OS_YieldThread__();
                    if (c->peerWindow != 0) break;
                }
                if (c->peerWindow == 0) flag = 1;
            }
        } else {
            flag = 0;
        }
        if (n >= l1) {
            d1 = d2 + (n - l1);
            l1 = l2 - (n - l1);
            d2 = 0;
            l2 = 0;
        } else {
            d1 += n;
            l1 -= n;
        }
    }
    return total;
}

s32 CPSi_SocWrite2(u8 *d1, u32 l1, u8 *d2, u32 l2) {
    CPSSoc *c = (*(UnkStruct_02129724_CPSi_SocWrite2 *)&OSi_ThreadInfo).cur->pcb;
    s32 r;
    if (c != 0) {
        if (c->state == 0xa) {
            if (l1 != 0) send_udp(d1, l1, (W68Sock12 *)c);
            if (l2 != 0) send_udp(d2, l2, (W68Sock12 *)c);
            r = l1 + l2;
        } else if (c->state == 0xb) {
            if (l1 != 0) send_ping((s32)d1, l1, c);
            if (l2 != 0) send_ping((s32)d2, l2, c);
            r = l1 + l2;
        } else if (c->isSsl != 0) {
            r = CPSi_SslWrite2(d1, l1, d2, l2, c);
        } else {
            r = CPSi_TcpWrite2Raw(d1, l1, d2, l2, c);
        }
        if (wfailed.closed == 0) return r;
    }
    return 0;
}

u32 CPS_SocWrite(u8 *d, u32 len) {
    W41Pcb *c = (*(UnkStruct_02129724_CPS_SocWrite *)&OSi_ThreadInfo).cur->pcb;
    u32 n;
    if (c != 0) {
        if (c->pendlen != 0) {
            n = CPSi_SocWrite2(c->pend, c->pendlen, d, len);
            if (n < c->pendlen) {
                ((void (*)(const void *, void *, u32))MI_CpuMove)(c->pend + n, c->pend, c->pendlen - n);
                c->pendlen -= n;
                return 0;
            }
            n -= c->pendlen;
            c->pendlen = 0;
            return n;
        }
        return CPSi_SocWrite2(d, len, 0, 0);
    }
    return 0;
}

s32 CPS_SocGetLength(void) {
    CPSSoc *c = (*(UnkStruct_02129724_CPS_SocGetLength *)&OSi_ThreadInfo).cur->pcb;
    if (c != 0) {
        if (c->state == 4) tck_send_ack(c, 1);
        if (c->isSsl != 0) return CPSi_SslGetLength(c);
        if (c->recvLength == 0 && c->state != 4 && (u8)(c->state + 246) > 1U) return -1;
        return c->recvLength;
    }
    return 0;
}

void CPS_SocFlush(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)((u8 *)&OSi_ThreadInfo) + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x6c);
        if (t1 != 0) {
            CPSi_SocWrite2((u8 *)*(u32 *)((u8 *)t0 + 0x68), t1, 0, 0);
            *(u32 *)((u8 *)t0 + 0x6c) = 0;
        }
    }
}

BOOL check_ip_conflict(void) {
    u32 t;
    send_arprequest(wfailed.ip);
    OS_Sleep(100);
    send_arprequest(wfailed.ip);
    t = (u32)(OS_GetTick() >> 16);
    while (wfailed.poll() != 0 && (s32)((u32)(OS_GetTick() >> 16) - t) < 0x17) {
        if (wfailed.abort != 0) return FALSE;
        OS_Sleep(100);
    }
    return TRUE;
}

void set_fixed_ip(void) {
    ((s32 (*)())*(u32 *)((u8 *)((u8 *)&wfailed) + 0x28))(*(u32 *)((u8 *)((u8 *)&wfailed) + 0x28));
    s32 t0 = *(u32 *)((u8 *)((u8 *)&wfailed) + 0x50);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())check_ip_conflict)(t0);
        if (t1 == 0) {
            reset_network_vars(4);
        }
    }
}

#pragma thumb reset

static inline BOOL Lost_020bbbcc(void)
{
    if ((*(UnkCtx_020bbbcc *)&wfailed).check != 0) {
        if ((*(UnkCtx_020bbbcc *)&wfailed).check() == 0) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

#pragma thumb on
void scavenger(void)
{
    u32 renew;
    u32 retry;
    BOOL first;
    s32 state;
    u32 t;
    s32 i;
    BOOL fail;

    state = 0;
    (*(UnkCtx_020bbbcc *)&wfailed).quit = state;
    MI_CpuFill8(&scavenger_soc, 0, 0xa0);
    scavenger_soc.recvBufferSize = 0x180;
    scavenger_soc.recvBuffer = scavenger_rcvbuf;
    scavenger_soc.sendBufferSize = 0x180;
    scavenger_soc.sendBuffer = scavenger_sndbuf;
    CPS_SocRegister((s32)&scavenger_soc);
    retry = 1;
    renew = 1;
    (*(UnkCtx_020bbbcc *)&wfailed).state = 1;
    first = TRUE;
    for (;;) {
        OS_Sleep(1000);
        if ((*(UnkCtx_020bbbcc *)&wfailed).quit != 0) {
            break;
        }
        t = (u32)(OS_GetTick() >> 16);
        if ((*(UnkCtx_020bbbcc *)&wfailed).poll() != 0) {
            if (--renew == 0) {
                if ((*(UnkCtx_020bbbcc *)&wfailed).flags & 1) {
                    if (state == 0) {
                        set_fixed_ip();
                        state = 1;
                    }
                } else {
                    switch (state) {
                    case 0:
                        if (first) {
                            (*(UnkCtx_020bbbcc *)&wfailed).state = 2;
                            first = FALSE;
                        }
                        if (!dhcp_discover_server() || (fail = FALSE, !dhcp_request_server(&renew, 0))) {
                            set_fixed_ip();
                            state = 3;
                        } else {
                            if ((*(UnkCtx_020bbbcc *)&wfailed).check != 0 && (*(UnkCtx_020bbbcc *)&wfailed).check() == 0) {
                                fail = TRUE;
                            }
                            if (fail) {
                                reset_network_vars(5);
                                set_fixed_ip();
                                state = 3;
                            } else {
                                state = 1;
                                if (!check_ip_conflict()) {
                                    reset_network_vars(4);
                                    state = 3;
                                }
                            }
                        }
                        break;
                    case 1:
                        if (dhcp_request_server(&renew, 1) == 0 && renew < 0x3c) {
                            state = 2;
                        } else if (Lost_020bbbcc()) {
                            reset_network_vars(5);
                            set_fixed_ip();
                            state = 3;
                        } else if (!check_ip_conflict()) {
                            reset_network_vars(4);
                            state = 3;
                        }
                        break;
                    case 2:
                        if (dhcp_request_server(&renew, 2)) {
                            fail = Lost_020bbbcc();
                            if (fail) {
                                reset_network_vars(5);
                                set_fixed_ip();
                                state = 3;
                            } else {
                                state = 1;
                                if (!check_ip_conflict()) {
                                    reset_network_vars(4);
                                    state = 3;
                                }
                            }
                        } else if (renew < 0x3c) {
                            reset_network_vars(3);
                            state = 0;
                            retry = 1;
                            renew = 1;
                        }
                        break;
                    case 3:
                        break;
                    }
                }
            }
        } else {
            retry = 1;
            reset_network_vars(1);
            state = 0;
            renew = retry;
        }
        for (i = 0; i < 8; i++) {
            ArpEntry *e = &arpcache[i];
            if (arpcache[i].ip != 0 && (s16)(t - e->time) > 0x3bd) {
                e->ip = 0;
            }
        }
        if ((*(UnkCtx_020bbbcc *)&wfailed).f2c != 0 && --retry == 0) {
            send_arprequest((*(UnkCtx_020bbbcc *)&wfailed).f2c);
            retry = 0x69;
        }
        {
            W41Sock_scavenger *s;
            for (s = (*(UnkSys_020bbbcc *)&OSi_ThreadInfo).list; s != 0; s = s->next) {
                W41Pcb *p = s->pcb;
                if (p != 0 && p->owner != 0) {
                    u8 ty = p->type;
                    if (ty == 3 && (s32)(t - p->iss) > 0x27) {
                        p->type = 1;
                        p->rport = p->pad1a;
                        p->ip = p->f20;
                    } else if (ty == 2 && (s32)(t - p->iss) > 0x27) {
                        if (p->state == 1) {
                            p->type = 0;
                            p->state = 0;
                            OS_WakeupThreadDirect((u8 *)p->owner);
                        }
                    } else if (ty != 4 && p->state == 2) {
                        p->state = 0;
                        OS_WakeupThreadDirect((u8 *)p->owner);
                    }
                }
            }
        }
        for (i = 0; i < 8; i++) {
            FragEntry *f = &fragtable[i];
            if (f->count != 0 && (s32)(t - f->time) > 0xef) {
                (*(UnkCtx_020bbbcc *)&wfailed).release(f->buffer);
                f->count = 0;
            }
        }
        CPSi_SslPeriodical(t);
        if ((*(UnkCtx_020bbbcc *)&wfailed).tick != 0) {
            (*(UnkCtx_020bbbcc *)&wfailed).tick();
        }
    }
    if (!((*(UnkCtx_020bbbcc *)&wfailed).flags & 1) && state != 3) {
        dhcp_release_server();
    }
    CPS_SocUnRegister();
}

void send_delayed_acks(void) {
    u32 min = (u32)-1;
    s32 en = OS_DisableInterrupts();
    u32 now = OS_GetTick();
    W41Sock_send_delayed_acks *s;
    CPSSoc *c;
    u32 el;
    for (s = (*(UnkStruct_02129724_send_delayed_acks *)&OSi_ThreadInfo).list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->state == 4 && c->delayedAckCount != 0) {
            el = now - c->ackTime;
            if (el >= 0x1991b) {
                tck_send_ack(c, 1);
            } else if ((u64)0x1991b - el < min) {
                min = 0x1991b - el;
            }
        }
    }
    if (min != (u32)-1) {
        OS_CancelAlarm(sDelayedAckAlarm_network);
        OS_SetAlarm((OSiAlarm *)sDelayedAckAlarm_network, min, ((void (*)(void *))delayed_ack_alarm), 0);
    }
    OS_RestoreInterrupts(en);
}

void delayed_ack_proc(void) {
    while (OS_IsThreadTerminated(scavenger_thread) == 0) {
        send_delayed_acks();
        OS_SleepThread(0);
    }
}

void delayed_ack_alarm(void) {
    OS_WakeupThreadDirect(sDelayedAckThread_network);
}

u8 *dhcp_setcommon(u8 *buf, s32 type) {
    MI_CpuFill8(buf, 0, 0xec);
    *(u16 *)(buf + 0) = 0x101;
    buf[2] = 6;
    *(u16 *)(buf + 4) = W41_SWAP16((u16)(wfailed.xid >> 16));
    *(u16 *)(buf + 6) = W41_SWAP16((u16)wfailed.xid);
    *(u16 *)(buf + 0xc) = W41_SWAP16((u16)(wfailed.ip >> 16));
    *(u16 *)(buf + 0xe) = W41_SWAP16((u16)wfailed.ip);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, buf + 0x1c, 6);
    *(u16 *)(buf + 0xec) = 0x8263;
    *(u16 *)(buf + 0xee) = 0x6353;
    *(u16 *)(buf + 0xf0) = 0x135;
    buf[0xf2] = type;
    buf[0xf3] = 0x3d;
    buf[0xf4] = 7;
    buf[0xf5] = 1;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, buf + 0xf6, 6);
    buf[0xfc] = 0xc;
    buf[0xfd] = 0xa;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(data_02113760, buf + 0xfe, 10);
    buf[0x108] = 0x37;
    buf[0x109] = 3;
    buf[0x10a] = 1;
    buf[0x10b] = 3;
    buf[0x10c] = 6;
    return buf + 0x10d;
}

s32 pad_mem(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 v0 = (s32)p2;
    if ((u32)(s32)p3 < (u32)(s32)p1) {
        ((s32 (*)())MI_CpuFill8)(v0, p0, ((s32)p1 - (s32)p3));
        v0 = (v0 + ((s32)p1 - (s32)p3));
    }
    return v0;
}

static inline u32 W41_Rand(void) {
    wfailed.seed = data_02121e58.mul * wfailed.seed + data_02121e58.add;
    return (u32)(wfailed.seed >> 32);
}

u32 dhcp_send_discover(void) {
    u8 *buf = data_021222fa;
    u8 *p;
    wfailed.xid = W41_Rand();
    p = dhcp_setcommon(buf, 1);
    if (wfailed.reqip != 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (u16)(wfailed.reqip >> 16) >> 8;
        p[3] = wfailed.reqip >> 16;
        p[4] = (u16)wfailed.reqip >> 8;
        p[5] = wfailed.reqip;
        p += 6;
    }
    *p++ = 0xff;
    CPS_SocWrite(buf, ((u8 * (*)(s32, u32, u8 *, u32))pad_mem)(0, 0x12c, p, p - buf) - buf);
    return wfailed.xid;
}

u32 dhcp_send_request(s32 renew) {
    u8 *buf = data_021222fa;
    u8 *p = dhcp_setcommon(buf, 3);
    if (renew == 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (u16)(wfailed.reqip >> 16) >> 8;
        p[3] = wfailed.reqip >> 16;
        p[4] = (u16)wfailed.reqip >> 8;
        p[5] = wfailed.reqip;
        p[6] = 0x36;
        p[7] = 4;
        p[8] = (u16)(wfailed.server >> 16) >> 8;
        p[9] = wfailed.server >> 16;
        p[10] = (u16)wfailed.server >> 8;
        p[11] = wfailed.server;
        p += 12;
    }
    *p++ = 0xff;
    CPS_SocWrite(buf, ((u8 * (*)(s32, u32, u8 *, u32))pad_mem)(0, 0x12c, p, p - buf) - buf);
    return wfailed.xid;
}

#define GET16(p) ((u16)(((p)[0] << 8) | (p)[1]))
#define GET32(p) (((u32)GET16(p) << 16) | GET16((p) + 2))
#define SW16(x) ((u16)(((x) >> 8) | ((x) << 8)))

s32 dhcp_analyze_response(u32 xid, s32 n) {
    u32 timeout;
    u32 start;
    u32 len;
    s32 ret;
    u8 *pkt;
    u8 *p;
    u8 *end;
    u32 yi;
    s32 code;
    u32 f2;

    timeout = kDhcpTimeouts_network[n] * 7;
    start = (u32)(OS_GetTick() >> 16);
    ret = 0;
    while ((*(UnkStruct_02121dd8_bc184 *)&wfailed).poll() != 0 && ret == 0 && (s32)((u32)(OS_GetTick() >> 16) - start) < (s32)timeout) {
        if (CPS_SocGetLength() == 0) {
            OS_YieldThread__();
            continue;
        }
        pkt = (u8 *)CPS_SocRead((u8 *)&len);
        if (len > 0xf0 && pkt[0] == 2 &&
            xid == (((u32)SW16(*(u16 *)(pkt + 4)) << 16) | SW16(*(u16 *)(pkt + 6))) &&
            maccmp((const u16 *)(pkt + 0x1c), (const u16 *)CPSMyMac) == 0) {
            ret = 3;
            yi = GET32(pkt + 0x10);
            end = pkt + len;
            if (pkt[0xec] == 0x63 && pkt[0xed] == 0x82 && pkt[0xee] == 0x53 && (p = pkt + 0xf0, pkt[0xef] == 0x63)) {
                f2 = (*(UnkStruct_02121dd8_bc184 *)&wfailed).flags & 2;
                while (p < end && (code = *p++) != 0xff) {
                    if (code == 0) continue;
                    switch (code) {
                    case 1:
                        (*(UnkStruct_02121dd8_bc184 *)&wfailed).mask = GET32(p + 1);
                        break;
                    case 3:
                        (*(UnkStruct_02121dd8_bc184 *)&wfailed).gw = GET32(p + 1);
                        break;
                    case 6:
                        if (f2 == 0) {
                            (*(UnkStruct_02121dd8_bc184 *)&wfailed).dns2 = (p[0] < 8) ? 0 : GET32(p + 5);
                            (*(UnkStruct_02121dd8_bc184 *)&wfailed).dns1 = GET32(p + 1);
                        }
                        break;
                    case 0x33:
                        (*(UnkStruct_02121dd8_bc184 *)&wfailed).lease = GET32(p + 1);
                        break;
                    case 0x35:
                        switch (p[1]) {
                        case 2:
                            (*(UnkStruct_02121dd8_bc184 *)&wfailed).offer = yi;
                            ret = 1;
                            break;
                        case 5:
                            (*(UnkStruct_02121dd8_bc184 *)&wfailed).ip = yi;
                            ret = 2;
                            break;
                        }
                        break;
                    case 0x36:
                        (*(UnkStruct_02121dd8_bc184 *)&wfailed).server = GET32(p + 1);
                        break;
                    }
                    p += p[0] + 1;
                }
            }
        }
        CPS_SocConsume(len);
    }
    return ret;
}

BOOL dhcp_discover_server(void) {
    s32 r;
    s32 i;
    CPS_SocUse();
    CPS_SocDatagramMode();
    CPS_SocBind(0x44, 0x43, (u32)-1);
    for (i = 0; i < 5; i++) {
        r = dhcp_analyze_response(dhcp_send_discover(), i);
        if (r == 1) break;
    }
    CPS_SocRelease();
    return r == 1 ? TRUE : FALSE;
}

BOOL dhcp_request_server(u32 *out, s32 mode) {
    s32 r;
    s32 i;
    u32 t;
    CPS_SocUse();
    CPS_SocDatagramMode();
    if (mode == 1) {
        CPS_SocBind(0x44, 0x43, wfailed.server);
    } else {
        CPS_SocBind(0x44, 0x43, (u32)-1);
    }
    for (i = 0; i < 5; i++) {
        r = dhcp_analyze_response(dhcp_send_request(mode), i);
        if (r != 0 && r != 1) break;
    }
    CPS_SocRelease();
    if (r == 2) {
        *out = wfailed.lease >> 1;
        wfailed.renew = wfailed.lease * 3 >> 3;
        return TRUE;
    }
    t = wfailed.renew >> 1;
    wfailed.renew = t;
    *out = t;
    switch (mode) {
    case 1:
        if (t < 0x3c) {
            *out = 1;
            wfailed.renew = wfailed.lease >> 3;
        }
        break;
    case 2:
        if (t < 0x3c) *out = 1;
        break;
    }
    return FALSE;
}

void dhcp_release_server(void) {
    CPS_SocUse();
    CPS_SocDatagramMode();
    CPS_SocBind(0x44, 0x43, *(u32 *)((u8 *)((u8 *)&wfailed) + 0x1c));
    s32 t0 = (s32)dhcp_setcommon(data_021222fa, 7);
    *(u8 *)t0 = 0xff;
    s32 t1 = pad_mem(0, 0x12c, (t0 + 0x1), ((t0 + 0x1) - (s32)data_021222fa));
    CPS_SocWrite(data_021222fa, (t1 - (s32)data_021222fa));
    CPS_SocRelease();
}

u8 *dns_skipname(u8 *p) {
    u32 n;
    while ((n = *p++) != 0) {
        if ((n & 0xc0) == 0xc0) return p + 1;
        p += n;
    }
    return p;
}

/* u32 sum keeps "base + 6" and "base + 8" as separate bases indexed by off */
#define AT(p, off) ((u8 *)((u32)(p) + (off)))

/* DNS message header (big-endian fields) followed by the question */

/* Send one DNS query and wait for its answer. Returns the address (or 1 for a
 * PTR name copied to out, 2 if it did not fit), 0 on timeout, -1 on error. */
s32 resolve_common(u8 *name, u32 type, u16 id, u8 *out, u32 outmax) {
    u32 start;
    u32 len;
    DnsQuery h;
    u8 *lenp;
    u8 *p;
    s32 ret;
    u8 *pkt;
    u32 c;
    u32 cnt;
    u8 *end;
    u32 rdlen;

    h.id = SW16(id);
    if (type != 0x20) {
        h.flags = 1;
    } else {
        h.flags = 0x1001;
    }
    h.questionCount = 0x100;
    h.answerCount = 0;
    h.authorityCount = 0;
    h.additionalCount = 0;
    lenp = h.question;
    p = lenp + 1;
    len = 0;
    while ((c = *name++) != 0) {
        if (p - (u8 *)&h > 0x3c) return -1;
        if (c != '.') {
            *p++ = c;
            len++;
        } else {
            if (len == 0) continue;
            *lenp = len;
            lenp = p;
            p++;
            len = 0;
        }
    }
    *lenp = len;
    ret = 0;
    p[0] = 0;
    p[1] = type >> 8;
    p[2] = type;
    p[3] = 0;
    p[4] = 1;
    CPS_SocWrite((u8 *)&h, p + 5 - (u8 *)&h);
    start = (u32)(OS_GetTick() >> 16);
    while (wfailed.poll() != 0 && ret == 0 && (s32)((u32)(OS_GetTick() >> 16) - start) < 0xf) {
        if (CPS_SocGetLength() == 0) {
            OS_Sleep(10);
            continue;
        }
        pkt = (u8 *)CPS_SocRead((u8 *)&len);
        if (len > 0xc && SW16(*(u16 *)pkt) == id) {
            if ((pkt[3] & 0xf) == 3) {
                ret = -1;
            } else if ((pkt[3] & 0xf) == 0) {
                end = pkt + len;
                cnt = GET16(pkt + 4);
                pkt += 0xc;
                while (cnt-- != 0) pkt = dns_skipname(pkt) + 4;
                while (pkt < end) {
                    pkt = dns_skipname(pkt);
                    rdlen = GET16(pkt + 8);
                    if (type == GET16(pkt)) {
                        if (type != 0xc) {
                            /* last four bytes of the record data */
                            ret = ((u32)GET16(AT(pkt + 6, rdlen)) << 16) | GET16(AT(pkt + 8, rdlen));
                        } else if (rdlen <= outmax) {
                            ((void (*)(const void *, void *, u32))MI_CpuCopy)(pkt + 10, out, rdlen);
                            ret = 1;
                        } else {
                            ret = 2;
                        }
                        break;
                    }
                    pkt += rdlen + 10;
                }
            }
        }
        CPS_SocConsume(len);
    }
    return ret;
}

u32 strtol10(u8 *s, u8 **end) {
    u32 v;
    u8 d;
    *end = s;
    v = 0;
    for (;;) {
        d = (u8)(*s - '0');
        if (d > 9) break;
        v = d + v * 10;
        *end = ++s;
    }
    return v;
}

BOOL rawip(u8 *s, u32 *out) {
    u8 *e;
    u32 ip = 0;
    s32 i;
    u32 v;
    for (i = 0; i < 4; i++) {
        ip <<= 8;
        v = strtol10(s, &e);
        if (s == e) return FALSE;
        s = e;
        if (v > 0xff || (i != 3 && *s++ != '.') || (i == 3 && *s != 0)) return FALSE;
        ip |= v;
    }
    *out = ip;
    return TRUE;
}

s32 resolve_sub(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 == 0) {
        return -1;
    }
    ((s32 (*)())CPS_SocUse)(p0);
    CPS_SocDatagramMode();
    CPS_SocBind(0, 0x35, p1);
    s32 t0 = ((s32 (*)())resolve_common)(p0, 1, p2, 0, 0);
    CPS_SocRelease();
    return t0;
}

#pragma thumb reset

