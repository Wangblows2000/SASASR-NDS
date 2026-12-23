#include <nitro/types.h>
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/init/crt0.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"
#include "libs/NitroWiFi/ssl/ssl.h"

typedef struct UnkNet_020b9a94 UnkNet_020b9a94;
typedef struct UnkStruct_020ba230_s UnkStruct_020ba230_s;
typedef struct UnkStruct_02121dd8_CPS_Cleanup UnkStruct_02121dd8_CPS_Cleanup;
typedef struct UnkStruct_02121dd8_CPSi_RecvCallbackFunc UnkStruct_02121dd8_CPSi_RecvCallbackFunc;
typedef struct UnkStruct_02121dd8_arprequest UnkStruct_02121dd8_arprequest;
typedef struct UnkStruct_02121dd8_bb010 UnkStruct_02121dd8_bb010;
typedef struct UnkStruct_02121dd8_inq_arpcache UnkStruct_02121dd8_inq_arpcache;
typedef struct UnkStruct_02121dd8_ip_isme UnkStruct_02121dd8_ip_isme;
typedef struct UnkStruct_02121dd8_is_broadcast UnkStruct_02121dd8_is_broadcast;
typedef struct UnkStruct_02121dd8_receive_packet UnkStruct_02121dd8_receive_packet;
typedef struct UnkStruct_02121dd8_reset_network_vars UnkStruct_02121dd8_reset_network_vars;
typedef struct UnkStruct_02121dd8_send_arprequest UnkStruct_02121dd8_send_arprequest;
typedef struct UnkStruct_02121dd8_throw_packet UnkStruct_02121dd8_throw_packet;
typedef struct UnkStruct_021225d0 UnkStruct_021225d0;
typedef struct UnkStruct_02129724_check_listener UnkStruct_02129724_check_listener;
typedef struct UnkStruct_02129724_find_socket UnkStruct_02129724_find_socket;
typedef struct UnkStruct_02129724_process_icmp_reply UnkStruct_02129724_process_icmp_reply;
typedef struct UnkStruct_02129724_receive_packet UnkStruct_02129724_receive_packet;
typedef struct UnkStruct_02129724_reset_network_vars UnkStruct_02129724_reset_network_vars;
typedef struct UnkStruct_02129724_send_tcp UnkStruct_02129724_send_tcp;
typedef struct UnkStruct_02129724_tcp_send_handshake UnkStruct_02129724_tcp_send_handshake;
typedef struct UnkStruct_ArpPkt UnkStruct_ArpPkt;
typedef struct UnkStruct_Sock_reset_network_vars UnkStruct_Sock_reset_network_vars;
typedef struct UnkStruct_Tcb_reset_network_vars UnkStruct_Tcb_reset_network_vars;
typedef struct W198IpFree W198IpFree;
typedef struct W41Sock_check_listener W41Sock_check_listener;
typedef struct W41Sock_find_socket W41Sock_find_socket;
typedef struct W68Cap W68Cap;
typedef struct W68IpHdr_send_ip_frag W68IpHdr_send_ip_frag;
typedef struct W68NetSt W68NetSt;
typedef struct W68NetSt2 W68NetSt2;
typedef struct W68NetSt4 W68NetSt4;
typedef struct W68NetSt5 W68NetSt5;
typedef struct W68SockList W68SockList;
typedef struct W68TcpState W68TcpState;
typedef struct W68UdpCb W68UdpCb;
typedef struct W68UdpSock W68UdpSock;

struct UnkStruct_02121dd8_CPS_Cleanup {
    u8 pad[0x20];
    u32 f20;
    u8 pad24[0x30];
    u32 f54;
    u8 pad58[4];
    u32 f5c;
};

struct W68TcpState {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u16 f4;
    u16 f6;
    u8 pad8[4];
    u32 fc;
    u8 pad10[4];
    void *f14;
    void *f18;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    void *f28;
    u8 pad2c[0xc];
    u32 f38;
    u8 pad3c[8];
    void *f44;
    u8 pad48[0x14];
    u32 f5c;
    u32 f60;
    u32 f64;
    u8 pad68[0x10];
    CPSRand32Context rng;
};

struct UnkStruct_02121dd8_CPSi_RecvCallbackFunc {
    u8 pad[0x54];
    void *volatile thread;
};

struct UnkStruct_02121dd8_arprequest { u8 pad[0x50]; s32 active; };

struct UnkStruct_021225d0 {
    u32 src;       /* 0x00 */
    u16 count;     /* 0x04 */
    u16 id;        /* 0x06 */
    u16 total;     /* 0x08 */
    u16 len;       /* 0x0a */
    u16 start[8];  /* 0x0c */
    u16 end[8];    /* 0x1c */
    u32 time;      /* 0x2c */
    u8 *data;      /* 0x30 */
    u8 *buf;       /* 0x34 */
};

struct UnkStruct_02121dd8_bb010 {
    u8 pad0[0x14];
    void *(*alloc)(u32 n);   /* 0x14 */
    u8 pad18[0x44 - 0x18];
    void (*free)(void *p);   /* 0x44 */
};

struct W41Sock_check_listener {
    u8 pad[0x68];
    struct W41Sock_check_listener *next; /* 0x68 */
    u8 pad2[0x38];
    CPSSoc *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_check_listener { u8 pad[8]; W41Sock_check_listener *list; };

struct W68NetSt5 {
    u8 f0;
    u8 f1;
    u8 pad2[0x50 - 2];
    u32 myip;
};

struct W198IpFree {
    u8 pad[0x44];
    void (*free)(void *p);
};

typedef BOOL (*W68UdpRecvFn)(void *buf, u32 len, W68UdpCb *cb);

struct W68UdpCb {
    void *f0;
    int f4;
    u8 type;
    u8 pad9;
    u16 lport;
    u8 padc[0x14 - 0xc];
    u32 laddr;
    u16 rport;
    u8 pad1a[2];
    u32 raddr;
    u8 pad20[0x44 - 0x20];
    W68UdpRecvFn recv;
    u32 bufsize;
    void *buf;
    u32 rlen;
};

struct W68UdpSock {
    u8 pad0[0x68];
    W68UdpSock *next;
    u8 pad6c[0xa4 - 0x6c];
    W68UdpCb *cb;
};

struct W68SockList {
    u8 pad0[8];
    W68UdpSock *head;
};

struct W41Sock_find_socket {
    u8 pad[0x68];
    struct W41Sock_find_socket *next; /* 0x68 */
    u8 pad2[0x38];
    CPSSoc *pcb;          /* 0xa4 */
};

struct UnkStruct_02129724_find_socket { u8 pad[8]; W41Sock_find_socket *list; };

struct UnkStruct_02121dd8_inq_arpcache {
    u8 pad[0x50];
    u32 myAddr;
};

struct UnkStruct_02121dd8_ip_isme {
    u8 pad[0x50];
    u32 myAddr;
};

struct UnkStruct_02121dd8_is_broadcast {
    u8 pad[0x10];
    u32 netmask;
};

struct UnkStruct_020ba230_s {
    u8 pad[0x68];
    struct UnkStruct_020ba230_s *next;
    u8 pad2[0x38];
    CPSSoc *pcb;
};

struct UnkStruct_02129724_process_icmp_reply { u8 pad[8]; UnkStruct_020ba230_s *list; };

struct W68Cap {
    u8 pad0[0x20];
    u8 *buf;
    u8 pad24[0x5c - 0x24];
    volatile u32 size;
    volatile u32 wr;
    volatile u32 rd;
};

struct UnkStruct_02121dd8_receive_packet {
    u8 pad[0x20];
    u8 *buf;
    u8 pad24[0x30];
    void *volatile thread;
    u8 pad58[4];
    u32 size;
    volatile u32 writePos;
    volatile u32 readPos;
};

struct UnkStruct_02129724_receive_packet {
    u8 pad[4];
    void *current;
};

struct W68NetSt {
    u8 pad0[0x50];
    u32 myip;
};

struct UnkStruct_02121dd8_reset_network_vars {
    u8 pad[0x10];
    u32 f10;
    u8 pad14[8];
    u32 f1c;
    u8 pad20[0xc];
    u32 f2c;
    u8 pad30[0x14];
    void (*free)(void *p);
    u32 f48;
    u32 f4c;
    u32 f50;
    u8 pad54[0x1c];
    u32 f70;
    u32 f74;
};

struct UnkStruct_Tcb_reset_network_vars {
    void *thread;
    u32 waiting;
    u8 state;
};

struct UnkStruct_Sock_reset_network_vars {
    u8 pad[0x68];
    struct UnkStruct_Sock_reset_network_vars *next;
    u8 pad2[0x38];
    UnkStruct_Tcb_reset_network_vars *tcb;
};

struct UnkStruct_02129724_reset_network_vars {
    u8 pad[8];
    UnkStruct_Sock_reset_network_vars *list;
};

struct UnkStruct_ArpPkt {
    u8 dst[6];
    u8 src[6];
    u16 type;
    u8 htype[2];
    u8 ptype[2];
    u16 len;
    u8 op[2];
    u8 sha[6];
    u16 spa[2];
    u8 tha[6];
    u16 tpa[2];
};

struct UnkStruct_02121dd8_send_arprequest {
    u8 pad[0x50];
    u32 myAddr;
};

struct UnkNet_020b9a94 {
    u16 f0;
    u16 ipId;
    u8 pad4[0x4c];
    u32 myip;
};

struct W68IpHdr_send_ip_frag {
    u8 vhl;
    u8 tos;
    u16 len;
    u16 id;
    u16 frag;
    u8 ttl;
    u8 proto;
    u16 csum;
};

struct W68NetSt2 {
    u8 pad0[0x50];
    u32 myip;
};

struct UnkStruct_02129724_send_tcp { u8 pad[4]; void *f4; };

struct W68NetSt4 {
    u8 pad0[0x50];
    u32 myip;
};

struct UnkStruct_02129724_tcp_send_handshake { u8 pad[4]; void *f4; };

struct UnkStruct_02121dd8_throw_packet {
    u8 pad[0x20];
    u8 *buf;
    u8 pad24[0x38];
    u32 size;
    volatile u32 writePos;
    volatile u32 readPos;
};

#pragma thumb on

void CPS_SetAddressCheckCallback(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&wfailed) + 0x48) = p0;
}

void reset_network_vars(u32 a) {
    BOOL wasUp = TRUE;
    UnkStruct_Sock_reset_network_vars *s;
    s32 i;

    if ((*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f50 == 0) {
        wasUp = FALSE;
    }
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f4c = a;
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f50 = 0;
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f10 = 0;
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f2c = 0;
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f70 = 0;
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f74 = 0;
    (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).f1c = 0;
    if (wasUp) {
        MI_CpuFill8(arpcache, 0, 0x60);
        for (s = (*(UnkStruct_02129724_reset_network_vars *)&OSi_ThreadInfo).list; s != NULL; s = s->next) {
            UnkStruct_Tcb_reset_network_vars *tcb = s->tcb;
            if (tcb != NULL && tcb->thread != NULL) {
                if (tcb->state != 10 && tcb->state != 11) {
                    tcb->state = 0;
                }
                if (tcb->waiting != 0) {
                    tcb->waiting = 0;
                    OS_WakeupThreadDirect(tcb->thread);
                }
            }
        }
        for (i = 0; i < 8; i++) {
            if (fragtable[i].count != 0) {
                (*(UnkStruct_02121dd8_reset_network_vars *)&wfailed).free(fragtable[i].buffer);
                fragtable[i].count = 0;
            }
        }
        CPSi_SslCleanup();
    }
}

void OS_YieldThread__(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&wfailed) + 0x24);
    if (t0 == 0) {
        ((s32 (*)())OS_YieldThread)(t0);
        return;
    }
    ((s32 (*)())OS_Sleep)();
}

void empty_func(void) {
}

s32 default_link_is_on(void) {
    return 1;
}

static inline void W68_InitRand64(CPSRand32Context *r, u64 seed) {
    r->x = seed;
    r->mul = 0x5d588b656c078965ULL;
    r->add = 0x269ec3ULL;
}

static inline u32 W68_Rand64(CPSRand32Context *r, u32 max) {
    r->x = r->mul * r->x + r->add;
    return (u32)(((r->x >> 32) * max) >> 32);
}

void CPS_Startup(CPSConfig *c) {
    void *a;
    void *b;
    ((void (*)(void *))OSi_ReferSymbol)((void *)0x02000c3c);
    if (c->randSeed != 0) {
        W68_InitRand64(&(*(W68TcpState *)&wfailed).rng, c->randSeed);
    } else {
        W68_InitRand64(&(*(W68TcpState *)&wfailed).rng, OS_GetTick());
    }
    if ((a = c->alloc) != 0 && (b = c->free) != 0) {
        (*(W68TcpState *)&wfailed).f14 = a;
        (*(W68TcpState *)&wfailed).f44 = b;
    } else {
        (*(W68TcpState *)&wfailed).f14 = empty_func;
        (*(W68TcpState *)&wfailed).f44 = empty_func;
    }
    (*(W68TcpState *)&wfailed).fc = c->mode;
    if (c->mss != 0) {
        (*(W68TcpState *)&wfailed).f4 = c->mss;
    } else {
        (*(W68TcpState *)&wfailed).f4 = 0x5b4;
    }
    (*(W68TcpState *)&wfailed).f38 = c->requestedIp;
    (*(W68TcpState *)&wfailed).f24 = c->yieldWait;
    if (c->ipCallback != 0) {
        (*(W68TcpState *)&wfailed).f28 = c->ipCallback;
    } else {
        (*(W68TcpState *)&wfailed).f28 = empty_func;
    }
    if (c->linkIsOn != 0) {
        (*(W68TcpState *)&wfailed).f18 = c->linkIsOn;
    } else {
        (*(W68TcpState *)&wfailed).f18 = default_link_is_on;
    }
    (*(W68TcpState *)&wfailed).f20 = (u32)c->buf;
    (*(W68TcpState *)&wfailed).f5c = c->bufSize;
    (*(W68TcpState *)&wfailed).f64 = 0;
    (*(W68TcpState *)&wfailed).f60 = 0;
    (*(W68TcpState *)&wfailed).f6 = W68_Rand64(&(*(W68TcpState *)&wfailed).rng, 0xf88) + 0x400;
    OS_GetMacAddress((s32)CPSMyMac);
    (*(W68TcpState *)&wfailed).f1 = 0;
    OS_CreateThread((OSThread *)tcpip_thread, ((void (*)(void *))tcpip), 0, (u32)((u8 *)&pool_initialized), 0x800, helper_threads_priority);
    OS_CreateThread((OSThread *)scavenger_thread, ((void (*)(void *))scavenger), 0, (u32)tcpip_stack, 0x800, helper_threads_priority);
    OS_WakeupThreadDirect(tcpip_thread);
    OS_WakeupThreadDirect(scavenger_thread);
    OS_CreateAlarm(sDelayedAckAlarm_network);
    OS_CreateThread((OSThread *)sDelayedAckThread_network, ((void (*)(void *))delayed_ack_proc), 0, (u32)scavenger_stack, 0x800, helper_threads_priority - 1);
}

s32 CPS_CalmDown(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = OS_IsThreadTerminated(scavenger_thread);
    if (t1 == 0) {
        if (*(u32 *)((u8 *)((u8 *)&wfailed) + 0x58) == 0) {
            *(u32 *)((u8 *)((u8 *)&wfailed) + 0x58) = 1;
            ((s32 (*)())OS_WakeupThreadDirect)(scavenger_thread, 1);
        }
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

void CPS_SetScavengerCallback(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&wfailed) + 0x34) = p0;
}

void CPS_Cleanup(void) {
    u32 e;

    CPS_CalmDown();
    OS_JoinThread((OSThread *)scavenger_thread);
    OS_DestroyThread(tcpip_thread);
    OS_CancelAlarm(sDelayedAckAlarm_network);
    e = OS_DisableInterrupts();
    if (OS_IsThreadTerminated(sDelayedAckThread_network) == 0) {
        OS_WakeupThreadDirect(sDelayedAckThread_network);
    }
    OS_RestoreInterrupts(e);
    OS_JoinThread((OSThread *)sDelayedAckThread_network);
    (*(UnkStruct_02121dd8_CPS_Cleanup *)&wfailed).f54 = 0;
    reset_network_vars(0);
    (*(UnkStruct_02121dd8_CPS_Cleanup *)&wfailed).f20 = 0;
    (*(UnkStruct_02121dd8_CPS_Cleanup *)&wfailed).f5c = 0;
}

void CPS_SetThreadPriority(s32 p0) {
    *(u32 *)((u8 *)&helper_threads_priority) = p0;
    OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)tcpip_thread, p0);
    OS_SetThreadPriority((W49Thread_OS_SetThreadPriority *)scavenger_thread, p0);
}

u32 calc_checksum_do(const u32 *p, u32 len, u32 init) {
    u32 odd = (u32)p & 3;
    u32 sum = 0;
    u32 w;

    if (odd != 0) {
        p = (const u32 *)((u32)p & ~3);
        w = *p;
        p++;
        switch (odd) {
        case 1:
            w &= ~0xff;
            if (len < 3) {
                len += 1;
                goto tail;
            }
            len -= 3;
            break;
        case 2:
            w &= 0xffff0000;
            if (len < 2) {
                len += 2;
                goto tail;
            }
            len -= 2;
            break;
        default:
            w &= 0xff000000;
            len -= 1;
            break;
        }
        sum = w;
    }
    while (len >= 4) {
        w = *p;
        sum += w;
        if (sum < w) {
            sum++;
        }
        len -= 4;
        p++;
    }
    if (len != 0) {
        w = *p;
    tail:
        if (len == 1) {
            w = (u8)w;
        } else if (len == 2) {
            w = (u16)w;
        } else {
            w &= 0xffffff;
        }
        sum += w;
        if (sum < w) {
            sum++;
        }
    }
    sum = (sum & 0xffff) + (sum >> 16);
    sum = (sum & 0xffff) + (sum >> 16);
    if (!(odd & 1)) {
        sum = (sum >> 8) + ((sum << 8) & 0xff00);
    }
    sum += init;
    return (sum & 0xffff) + (sum >> 16);
}

s32 invert_checksum(s32 p0) {
    s32 v0 = ((s32)p0 ^ 0xffff);
    if (((s32)p0 ^ 0xffff) == 0) {
        v0 = 0xffff;
    }
    return v0;
}

void calc_checksum(s32 p0, s32 p1) {
    s32 t0 = calc_checksum_do((const u32 *)p0, p1, 0);
    invert_checksum(((u32)(t0 << 0x10) >> 0x10));
}

s32 check_tcpudpsum(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = calc_checksum_do((const u32 *)p0, p1, p3);
    s32 t1 = calc_checksum_do((const u32 *)((u8 *)p2 + 0xc), 8, t0);
    s32 v2 = (t1 + (s32)p1);
    if ((0x10000 & (t1 + (s32)p1)) != 0) {
        v2 = ((u32)((v2 + 0x1) << 0x10) >> 0x10);
    }
    if (v2 != 0xffff) {
        return 1;
    }
    return 0;
}

s32 ip_islocal(s32 p0) {
    s32 v0 = 1;
    if ((s32)p0 != -1) {
        s32 v1 = v0;
        if ((s32)p0 != 0x7f000001) {
            s32 v2 = v1;
            if (((s32)p0 & *(u32 *)((u8 *)((u8 *)&wfailed) + 0x10)) != (*(u32 *)((u8 *)((u8 *)&wfailed) + 0x50) & *(u32 *)((u8 *)((u8 *)&wfailed) + 0x10))) {
                v2 = 0;
            }
            v1 = v2;
        }
        v0 = v1;
    }
    return v0;
}

s32 get_targetip(s32 p0) {
    s32 t0 = ((s32 (*)())ip_islocal)();
    s32 v1 = (s32)p0;
    if (t0 == 0) {
        v1 = *(u32 *)((u8 *)((u8 *)&wfailed) + 0x2c);
    }
    return v1;
}

BOOL is_broadcast(u32 addr) {
    BOOL r = FALSE;

    if (ip_islocal(addr)) {
        u32 host = ~(*(UnkStruct_02121dd8_is_broadcast *)&wfailed).netmask;
        if (host == (host & addr)) {
            r = TRUE;
        }
    }
    return r;
}

s32 is_multicast(s32 p0) {
    if (((s32)p0 & 0xf0000000) == 0xe0000000) {
        return 1;
    }
    return 0;
}

static inline BOOL IsSelf(u32 addr) {
    BOOL r = TRUE;
    if ((*(UnkStruct_02121dd8_ip_isme *)&wfailed).myAddr != 0 && addr != (*(UnkStruct_02121dd8_ip_isme *)&wfailed).myAddr) {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLocal(u32 addr) {
    BOOL r = TRUE;
    if (!IsSelf(addr) && addr != 0x7f000001) {
        r = FALSE;
    }
    return r;
}

static inline BOOL IsLocalOrBroadcast(u32 addr) {
    BOOL r = TRUE;
    if (!IsLocal(addr) && !is_broadcast(addr)) {
        r = FALSE;
    }
    return r;
}

BOOL ip_isme(u32 addr) {
    BOOL r = TRUE;
    if (!IsLocalOrBroadcast(addr) && !is_multicast(addr)) {
        r = FALSE;
    }
    return r;
}

BOOL maccmp(const u16 *a, const u16 *b) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (*a++ != *b++) {
            return TRUE;
        }
    }
    return FALSE;
}

void send_packet(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)())MI_CpuCopy)(kSnapHeader_network, ((u8 *)p0 + 0x6), 6);
    s32 t0 = WCM_SendDCFData((void *)p0, ((u8 *)p0 + 0x6), (int)((u8 *)p1 + -0x6), (const void *)p2, p3);
    s32 v1 = 1;
    if (t0 >= 0) {
        v1 = 0;
    }
    *(u8 *)((u8 *)&wfailed) = v1;
}

void put_in_buffer(const u8 *dst, const u8 *src, const u8 *hdr, u32 len, const void *extra, u32 extralen) {
    u8 *buf = (*(W68Cap *)&wfailed).buf;
    u32 total;
    u16 rec;
    u32 end;
    if (buf == 0 || (*(W68Cap *)&wfailed).size == 0) {
        return;
    }
    total = len + extralen;
    if (total < 8 || total > 0x5e4) {
        return;
    }
    if (hdr[0] != kSnapHeader_network[0] || hdr[1] != kSnapHeader_network[1] || hdr[2] != kSnapHeader_network[2]) {
        return;
    }
    if (hdr[6] != 8) {
        return;
    }
    if (hdr[7] != 0 && hdr[7] != 6) {
        return;
    }
    rec = (total + 9) & ~1;
    end = (*(W68Cap *)&wfailed).wr + rec;
    if ((*(W68Cap *)&wfailed).wr < (*(W68Cap *)&wfailed).rd && (*(W68Cap *)&wfailed).rd <= end) {
        return;
    }
    if (end == (*(W68Cap *)&wfailed).size) {
        end = 0;
        if ((*(W68Cap *)&wfailed).rd == 0) {
            return;
        }
    } else if (end > (*(W68Cap *)&wfailed).size) {
        end = rec;
        if ((*(W68Cap *)&wfailed).rd <= rec) {
            return;
        }
    }
    if ((*(W68Cap *)&wfailed).wr + rec > (*(W68Cap *)&wfailed).size) {
        if ((*(W68Cap *)&wfailed).size - (*(W68Cap *)&wfailed).wr >= 2) {
            *(u16 *)(buf + (*(W68Cap *)&wfailed).wr) = 0;
        }
        (*(W68Cap *)&wfailed).wr = 0;
    }
    *(u16 *)((*(W68Cap *)&wfailed).buf + (*(W68Cap *)&wfailed).wr) = rec;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(src, (*(W68Cap *)&wfailed).buf + (*(W68Cap *)&wfailed).wr + 2, 6);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(dst, (*(W68Cap *)&wfailed).buf + (*(W68Cap *)&wfailed).wr + 8, 6);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(hdr + 6, (*(W68Cap *)&wfailed).buf + (*(W68Cap *)&wfailed).wr + 0xe, len - 6);
    if (extra != 0 && extralen != 0) {
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(extra, (*(W68Cap *)&wfailed).buf + (*(W68Cap *)&wfailed).wr + 8 + len, extralen);
    }
    (*(W68Cap *)&wfailed).wr = end;
}

void CPSi_RecvCallbackFunc(s32 a, s32 b, s32 c, s32 d) {
    put_in_buffer((const u8 *)a, (const u8 *)b, (const u8 *)c, d, 0, 0);
    if ((*(UnkStruct_02121dd8_CPSi_RecvCallbackFunc *)&wfailed).thread != NULL) {
        if (OS_IsThreadTerminated((*(UnkStruct_02121dd8_CPSi_RecvCallbackFunc *)&wfailed).thread) == 0) {
            OS_WakeupThreadDirect((*(UnkStruct_02121dd8_CPSi_RecvCallbackFunc *)&wfailed).thread);
        }
    }
}

u8 *receive_packet(u32 *outLen) {
    u32 e;
    u16 len;
    u8 *buf;

    e = OS_DisableInterrupts();
    while ((*(UnkStruct_02121dd8_receive_packet *)&wfailed).readPos == (*(UnkStruct_02121dd8_receive_packet *)&wfailed).writePos) {
        void *volatile cur = (*(UnkStruct_02129724_receive_packet *)&OSi_ThreadInfo).current;
        (*(UnkStruct_02121dd8_receive_packet *)&wfailed).thread = cur;
        OS_SleepThread((s32)NULL);
        (*(UnkStruct_02121dd8_receive_packet *)&wfailed).thread = NULL;
    }
    OS_RestoreInterrupts(e);
    buf = (*(UnkStruct_02121dd8_receive_packet *)&wfailed).buf;
    do {
        if ((*(UnkStruct_02121dd8_receive_packet *)&wfailed).size - (*(UnkStruct_02121dd8_receive_packet *)&wfailed).readPos < 2) {
            (*(UnkStruct_02121dd8_receive_packet *)&wfailed).readPos = 0;
        }
        len = *(u16 *)(buf + (*(UnkStruct_02121dd8_receive_packet *)&wfailed).readPos);
        if (len == 0) {
            (*(UnkStruct_02121dd8_receive_packet *)&wfailed).readPos = 0;
        }
    } while (len == 0);
    *outLen = len - 2;
    return (*(UnkStruct_02121dd8_receive_packet *)&wfailed).buf + (*(UnkStruct_02121dd8_receive_packet *)&wfailed).readPos + 2;
}

void throw_packet(void) {
    u32 e = OS_DisableInterrupts();

    (*(UnkStruct_02121dd8_throw_packet *)&wfailed).readPos += *(u16 *)((*(UnkStruct_02121dd8_throw_packet *)&wfailed).buf + (*(UnkStruct_02121dd8_throw_packet *)&wfailed).readPos);
    if ((*(UnkStruct_02121dd8_throw_packet *)&wfailed).readPos >= (*(UnkStruct_02121dd8_throw_packet *)&wfailed).size) {
        (*(UnkStruct_02121dd8_throw_packet *)&wfailed).readPos = 0;
    }
    OS_RestoreInterrupts(e);
}

u8 *inq_arpcache(u32 ip) {
    u32 e = OS_DisableInterrupts();
    u8 *mac = NULL;
    u32 i;

    if (ip == 0x7f000001 || ip == (*(UnkStruct_02121dd8_inq_arpcache *)&wfailed).myAddr) {
        mac = CPSMyMac;
    } else if (is_broadcast(ip) || is_multicast(ip)) {
        mac = mac_broadcast;
    } else {
        for (i = 0; i < 8; i++) {
            if (ip == arpcache[i].ip) {
                data_02121efa[i].time = (u16)(OS_GetTick() >> 16);
                mac = arpcache[i].mac;
                break;
            }
        }
    }
    OS_RestoreInterrupts(e);
    return mac;
}

#pragma thumb reset

#define SWAP16_RAW(v) ((u16)(((v) >> 8) | ((v) << 8)))

#pragma thumb on

void send_arprequest(u32 ip) {
    UnkStruct_ArpPkt pkt;
    u16 v;

    MI_CpuFill8(&pkt, 0, 0x2a);
    MI_CpuFill8(&pkt, 0xff, 6);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, pkt.src, 6);
    pkt.type = 0x608;
    pkt.htype[1] = 1;
    pkt.ptype[0] = 8;
    pkt.len = 0x406;
    pkt.op[1] = 1;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, pkt.sha, 6);
    v = (u16)((*(UnkStruct_02121dd8_send_arprequest *)&wfailed).myAddr >> 16);
    pkt.spa[0] = SWAP16_RAW(v);
    v = (u16)(*(UnkStruct_02121dd8_send_arprequest *)&wfailed).myAddr;
    pkt.spa[1] = SWAP16_RAW(v);
    v = (u16)(ip >> 16);
    pkt.tpa[0] = SWAP16_RAW(v);
    v = (u16)ip;
    pkt.tpa[1] = SWAP16_RAW(v);
    send_packet((s32)&pkt, 0x2a, 0, 0);
}

s32 arprequest(s32 a) {
    u32 i;
    u32 j;
    s32 r;
    for (i = 0; i < 6; i++) {
        send_arprequest(a);
        for (j = 0; j < kArpIntervals_network[i] / 100; j++) {
            if ((*(UnkStruct_02121dd8_arprequest *)&wfailed).active == 0) return 0;
            OS_Sleep(100);
            r = (s32)inq_arpcache(a);
            if (r != 0) return r;
        }
    }
    return 0;
}

void reg_arprequest(const u8 *mac, u32 ip, BOOL create) {
    u16 now;
    u32 i;
    u32 idx;
    u16 best;
    if (ip == 0x7f000001 || ip == (*(W68NetSt *)&wfailed).myip) {
        return;
    }
    if (!ip_islocal(ip)) {
        return;
    }
    if (is_multicast(ip)) {
        return;
    }
    now = (u16)(OS_GetTick() >> 16);
    for (i = 0; i < 8; i++) {
        if (arpcache[i].ip == ip) {
            arpcache[i].time = now;
            ((void (*)(const void *, void *, u32))MI_CpuCopy)(mac, arpcache[i].mac, 6);
            return;
        }
    }
    if (!create) {
        return;
    }
    best = 0;
    idx = 0;
    for (i = 0; i < 8; i++) {
        if (arpcache[i].ip == 0) {
            idx = i;
            break;
        }
        if ((s16)(now - arpcache[i].time) > best) {
            best = now - arpcache[i].time;
            idx = i;
        }
    }
    arpcache[idx].ip = ip;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(mac, arpcache[idx].mac, 6);
    arpcache[idx].time = now;
}

#pragma thumb reset

#define W41_SWAP16(x) ((u16)(((x) >> 8) | ((x) << 8)))
#define W41_IPADDR(p, off) (((u32)W41_SWAP16(*(u16 *)((u8 *)(p) + (off))) << 16) | W41_SWAP16(*(u16 *)((u8 *)(p) + (off) + 2)))

#pragma thumb on

void send_ether(u8 *buf, s32 len, s32 a2, s32 a3, u32 ip, u16 type) {
    u8 *mac;
    *(u16 *)(buf - 2) = W41_SWAP16(type);
    if (is_multicast(ip) == 0) {
        ip = (u32)get_targetip(ip);
        if (ip == 0) return;
        mac = inq_arpcache((u32)ip);
        if (mac == 0) mac = ((u8 * (*)(u8 *))arprequest)((u8 *)ip);
        if (mac == 0) return;
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(mac, buf - 14, 6);
    } else {
        buf[-14] = 1;
        buf[-13] = 0;
        buf[-12] = 0x5e;
        buf[-11] = (ip >> 16) & 0x7f;
        buf[-10] = ip >> 8;
        buf[-9] = ip;
    }
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, buf - 8, 6);
    buf -= 14;
    len += 14;
    send_packet((s32)buf, len, a2, a3);
}

#define W68_HTONS(x) ((((u16)(x)) >> 8) | (((u16)(x)) << 8))

void send_ip_frag(u8 *pkt, int hlen, const void *data, int dlen, u32 dst, int frag) {
    int en;
    u16 sum;
    ((W68IpHdr_send_ip_frag *)(pkt - 0x14))->len = W68_HTONS(hlen + 0x14 + dlen);
    ((W68IpHdr_send_ip_frag *)(pkt - 0x14))->frag = W68_HTONS(frag);
    ((W68IpHdr_send_ip_frag *)(pkt - 0x14))->csum = 0;
    sum = ((u16 (*)(void *, int))calc_checksum)(pkt - 0x14, 0x14);
    ((W68IpHdr_send_ip_frag *)(pkt - 0x14))->csum = W68_HTONS(sum);
    if (dst != 0x7f000001 && dst != (*(W68NetSt2 *)&wfailed).myip) {
        send_ether(pkt - 0x14, hlen + 0x14, (s32)data, dlen, dst, 0x800);
    }
    if (dst == 0x7f000001 || dst == (*(W68NetSt2 *)&wfailed).myip || is_multicast(dst)) {
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(kSnapHeader_network, pkt - 0x1c, 8);
        en = OS_DisableInterrupts();
        put_in_buffer(CPSMyMac, CPSMyMac, pkt - 0x1c, hlen + 0x1c, data, dlen);
        OS_RestoreInterrupts(en);
    }
}

#pragma thumb reset

#define HTONS_020b9a94(x) (u16)(((int)(x) >> 8) | ((int)(x) << 8))

#pragma thumb on
void send_ip(u8 *pkt, u32 hlen, const u8 *data, u32 dlen, u32 dst, u8 proto)
{
    u16 off;
    const u8 *hp;
    u32 n;
    u16 id;

    pkt[-0x14] = 0x45;
    off = 0;
    pkt[-0x13] = off;
    (*(UnkNet_020b9a94 *)&wfailed).ipId++;
    id = *(volatile u16 *)&(*(UnkNet_020b9a94 *)&wfailed).ipId;
    *(u16 *)(pkt - 0x10) = HTONS_020b9a94(id);
    pkt[-0xc] = 0x80;
    pkt[-0xb] = proto;
    *(u16 *)(pkt - 8) = HTONS_020b9a94((u16)((*(UnkNet_020b9a94 *)&wfailed).myip >> 16));
    *(u16 *)(pkt - 6) = HTONS_020b9a94((u16)(*(UnkNet_020b9a94 *)&wfailed).myip);
    *(u16 *)(pkt - 4) = HTONS_020b9a94((u16)(dst >> 16));
    *(u16 *)(pkt - 2) = HTONS_020b9a94((u16)dst);
    if (hlen > 1480) {
        hp = pkt;
        while (hlen > 1480) {
            send_ip_frag(pkt, 0, hp, 1480, dst, off | 0x2000);
            hp += 1480;
            hlen -= 1480;
            off += 185;
        }
        if (hlen != 0) {
            if (dlen != 0) {
                send_ip_frag(pkt, 0, hp, hlen, dst, off | 0x2000);
            } else {
                send_ip_frag(pkt, 0, hp, hlen, dst, off);
            }
            off += (u16)(hlen >> 3);
            hlen = 0;
        }
    }
    while (hlen + dlen > 1480) {
        n = 1480 - hlen;
        send_ip_frag(pkt, hlen, data, n, dst, off | 0x2000);
        data += n;
        dlen -= n;
        hlen = 0;
        off += 185;
    }
    if (hlen + dlen != 0) {
        send_ip_frag(pkt, hlen, data, dlen, dst, off);
    }
}

void send_ping(s32 a0, s32 a1, CPSSoc *p) {
    u16 *h = (u16 *)(p->sendBuffer + 0x22);
    u16 s;
    u16 id;
    h[0] = 8;
    h[2] = OSi_ThreadInfo.f4;
    h[1] = 0;
    id = wfailed.seq;
    p->localPort = id;
    wfailed.seq = id + 1;
    h[3] = id;
    s = ((u16 (*)(u16))invert_checksum)((u16)calc_checksum_do((void *)a0, a1, calc_checksum_do((const u32 *)h, 8, 0)));
    h[1] = (u16)((s >> 8) | (s << 8));
    send_ip((u8 *)h, 8, (const u8 *)a0, a1, p->remoteIp, 1);
}

static inline u16 W68_Htons(u16 x) {
    return (u16)((x >> 8) | (x << 8));
}

void send_udp(const void *data, int len, W68Sock12 *s) {
    u8 *buf = s->buf;
    u8 *udp = buf + 0x22;
    u16 sum;
    *(u16 *)(udp - 0xc) = W68_HTONS((*(W68NetSt4 *)&wfailed).myip >> 16);
    *(u16 *)(udp - 0xa) = W68_HTONS((*(W68NetSt4 *)&wfailed).myip);
    *(u16 *)(udp - 8) = W68_HTONS(s->dst >> 16);
    *(u16 *)(udp - 6) = W68_HTONS(s->dst);
    *(u16 *)(udp - 4) = 0x1100;
    ((UdpHeader *)udp)->length = W68_Htons(len + 8);
    *(u16 *)(udp - 2) = ((UdpHeader *)udp)->length;
    ((UdpHeader *)udp)->dstPort = W68_Htons(s->dport);
    ((UdpHeader *)(buf + 0x22))->srcPort = W68_Htons(s->sport);
    ((UdpHeader *)udp)->checksum = 0;
    sum = ((u16 (*)(u16))invert_checksum)(calc_checksum_do(data, len, calc_checksum_do((const u32 *)(udp - 0xc), 0x14, 0)));
    ((UdpHeader *)udp)->checksum = W68_HTONS(sum);
    send_ip(udp, 8, data, len, s->dst, 0x11);
}

static inline u16 SWAP16(u16 x) {
    return (u16)((x >> 8) | (x << 8));
}
/* pseudo-header halfword, stored just before the TCP header */
#define PH(h, off) (*(u16 *)((u8 *)(h) - (off)))
/* halfword k of SACK block i; the byte-offset form is needed to match */
#define SACK(h, i, k) (*(u16 *)((u8 *)(h) + 0x18 + (i) * 8 + (k) * 2))

/* build and send one TCP segment; returns the payload length used */
u32 send_tcp(void *data, u32 len, CPSSoc *t, u8 flags) {
    TcpHeader *h;
    s32 nblk;
    u32 syn;
    u32 hlen;
    s32 best;
    s32 prev;
    s32 i;
    u32 ie;
    u32 opt;
    u16 m;
    u32 max;

    if (!(flags & 5) && t->state == 0) {
        return len;
    }
    if ((*(UnkStruct_02129724_send_tcp *)&OSi_ThreadInfo).f4 == tcpip_thread) {
        h = (TcpHeader *)data_02121eb6;
    } else {
        h = (TcpHeader *)(t->sendBuffer + 0x22);
    }
    syn = flags & 2;
    if (syn) {
        hlen = 0x1c;
    } else if ((flags & 0x10) && t->isSackPermitted && t->sack[0].start != 0) {
        prev = -1;
        best = prev;
        nblk = 0;
        ie = OS_DisableInterrupts();
        for (;;) {
            for (i = 0; i < 4 && t->sack[i].start != 0; i++) {
                if ((best < 0 || t->sack[best].age < t->sack[i].age) && (prev < 0 || t->sack[i].age < t->sack[prev].age)) {
                    best = i;
                }
            }
            if (best < 0) {
                break;
            }
            prev = best;
            SACK(h, nblk, 0) = SWAP16((t->recvNext + t->sack[best].start - t->recvLength) >> 16);
            SACK(h, nblk, 1) = SWAP16(t->recvNext + t->sack[best].start - t->recvLength);
            SACK(h, nblk, 2) = SWAP16((t->recvNext + t->sack[best].start - t->recvLength + t->sack[best].length) >> 16);
            SACK(h, nblk, 3) = SWAP16(t->recvNext + t->sack[best].start - t->recvLength + t->sack[best].length);
            best = -1;
            nblk++;
        }
        OS_RestoreInterrupts(ie);
        opt = 0x01010500 | (nblk * 8 + 2);
        h->options[0] = SWAP16(opt >> 16);
        h->options[1] = SWAP16(opt);
        hlen = nblk * 8 + 0x18;
        m = t->peerMss;
        if (m >= wfailed.mtu) {
            m = wfailed.mtu;
        }
        max = m - 4 - nblk * 8;
        if (len > max) {
            len = max;
            len &= ~1;
        }
    } else {
        hlen = 0x14;
    }
    PH(h, 0xc) = SWAP16(wfailed.ip >> 16);
    PH(h, 0xa) = SWAP16(wfailed.ip);
    PH(h, 0x8) = SWAP16(t->remoteIp >> 16);
    PH(h, 0x6) = SWAP16(t->remoteIp);
    PH(h, 0x4) = 0x600;
    PH(h, 0x2) = SWAP16(hlen + len);
    h->srcPort = SWAP16(t->localPort);
    h->dstPort = SWAP16(t->remotePort);
    h->sequence[0] = SWAP16(t->sendNext >> 16);
    h->sequence[1] = SWAP16(t->sendNext);
    t->recvAcked = t->recvNext;
    h->acknowledge[0] = SWAP16(t->recvNext >> 16);
    t->recvAcked = t->recvNext;
    h->acknowledge[1] = SWAP16(t->recvNext);
    h->dataOffset = hlen << 2;
    h->flags = flags;
    t->advertisedWindow = t->recvBufferSize - t->recvLength;
    h->window = SWAP16(*(volatile u16 *)&t->advertisedWindow);
    h->checksum = 0;
    h->urgent = 0;
    if (syn) {
        h->options[0] = SWAP16((u32)(wfailed.mtu + 0x02040000) >> 16);
        h->options[1] = SWAP16(wfailed.mtu + 0x02040000);
        h->sack[0][0] = 0x101;
        h->sack[0][1] = 0x204;
    }
    if (flags & 0x10) {
        t->delayedAckCount = 0;
        t->ackTime = OS_GetTick();
    }
    {
        u16 sum = ((u16 (*)(u16))invert_checksum)(((u32 (*)(const void *, u32, u32))calc_checksum_do)(data, len, ((u32 (*)(const void *, u32, u32))calc_checksum_do)((u8 *)h - 0xc, hlen + 0xc, 0)));
        h->checksum = SWAP16(sum);
    }
    t->sendNext += len;
    if (flags & 3) {
        t->sendNext++;
    }
    send_ip((u8 *)h, hlen, data, len, t->remoteIp, 6);
    return len;
}

void reply_arp(u8 *p) {
    *(u16 *)(p + 6) = 0x200;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(p + 8, p + 0x12, 10);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, p + 8, 6);
    *(u16 *)(p + 0xe) = W41_SWAP16((u16)(wfailed.ip >> 16));
    *(u16 *)(p + 0x10) = W41_SWAP16((u16)wfailed.ip);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(p + 0x12, p - 0xe, 6);
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(CPSMyMac, p - 8, 6);
    send_packet((s32)(p - 0xe), 0x2a, 0, 0);
}

#define W68_NTOHS(x) ((u16)(((x) >> 8) | ((x) << 8)))

void dispatch_arp(W68ArpPkt *p, u32 len) {
    u16 op;
    BOOL same;
    u32 sip;
    u32 myip;
    BOOL forme;
    if (len < 0x1c) {
        return;
    }
    if (!maccmp((const u16 *)p->sha, (const u16 *)CPSMyMac)) {
        return;
    }
    if ((*(W68NetSt5 *)&wfailed).myip == 0) {
        return;
    }
    if (p->hw != 0x100 || p->proto != 8 || p->lens != 0x406) {
        return;
    }
    op = W68_NTOHS(p->op);
    if (op != 1 && op != 2) {
        return;
    }
    same = TRUE;
    sip = ((u32)W68_NTOHS(p->spa[0]) << 16) | W68_NTOHS(p->spa[1]);
    myip = *(volatile u32 *)&(*(W68NetSt5 *)&wfailed).myip;
    if (sip != myip) {
        same = FALSE;
    }
    forme = (myip == (((u32)W68_NTOHS(p->tpa[0]) << 16) | W68_NTOHS(p->tpa[1]))) ? TRUE : FALSE;
    if (!same) {
        reg_arprequest(p->sha, sip, forme);
    }
    if (op == 1 && forme) {
        reply_arp((u8 *)p);
        return;
    }
    if (op == 2 && forme && same) {
        (*(W68NetSt5 *)&wfailed).f1 = 1;
    }
}

void reply_icmp(u8 *ip, u8 *icmp, s32 len) {
    u8 *e = (u8 *)get_targetip(W41_IPADDR(ip, 0xc));
    u32 sum;
    if (e == 0) return;
    if (inq_arpcache((u32)e) == 0) {
        send_arprequest((u32)e);
        return;
    }
    icmp[0] = 0;
    sum = *(u16 *)(icmp + 2) + 8;
    *(u16 *)(icmp + 2) = sum + (sum >> 16);
    send_ip(icmp, len, 0, 0, W41_IPADDR(ip, 0xc), 1);
}

void process_icmp_reply(u8 *ip, u8 *icmp, u32 len) {
    s32 en = OS_DisableInterrupts();
    UnkStruct_020ba230_s *s;
    CPSSoc *c;
    for (s = (*(UnkStruct_02129724_process_icmp_reply *)&OSi_ThreadInfo).list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->state == 0xb && (u16)c->owner == *(u16 *)(icmp + 4) &&
            c->localPort == *(u16 *)(icmp + 6) && c->recvLength == 0 && c->remoteIp == W41_IPADDR(ip, 0xc)) {
            len -= 8;
            if (len > c->recvBufferSize) {
                c->recvLength = c->recvBufferSize;
            } else {
                c->recvLength = len;
            }
            icmp += 8;
            ((void (*)(const void *, void *, u32))MI_CpuCopy)(icmp, c->recvBuffer, c->recvLength);
            if (c->waitReason == 3) {
                c->waitReason = 0;
                OS_WakeupThreadDirect((u8 *)(u32)c->owner);
            }
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

s32 valid_IP(s32 p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = ((s32 (*)())is_broadcast)();
        if (t0 == 0) {
            s32 t1 = is_multicast(p0);
            if (t1 == 0) {
                if ((s32)p1 != 0) {
                    s32 t2 = ((s32 (*)())is_broadcast)(p1);
                    if (t2 == 0) {
                        s32 t3 = is_multicast(p1);
                        if (t3 == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void dispatch_icmp(u8 *ip, u8 *icmp, u32 len) {
    if (len < 8) return;
    if (((u32 (*)(u8 *, u32))calc_checksum)(icmp, len) != 0xffff) return;
    if (valid_IP(W41_IPADDR(ip, 0xc), W41_IPADDR(ip, 0x10)) == 0) return;
    switch (icmp[0]) {
    case 0:
        process_icmp_reply(ip, icmp, len);
        break;
    case 8:
        reply_icmp(ip, icmp, len);
        break;
    }
}

CPSSoc *check_listener(u8 *ip, u8 *udp) {
    CPSSoc *c;
    W41Sock_check_listener *s;
    for (s = (*(UnkStruct_02129724_check_listener *)&OSi_ThreadInfo).list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && c->state == 1 && c->localPort == W41_SWAP16(*(u16 *)(udp + 2)) &&
            (c->remotePort == 0 || c->remotePort == W41_SWAP16(*(u16 *)udp))) {
            if (c->remoteIp == 0 || c->remoteIp == W41_IPADDR(ip, 0xc)) return c;
        }
    }
    return 0;
}

BOOL check_socket(u8 *ip, u8 *tcp, CPSSoc *c) {
    BOOL r, d, b, a;
    r = FALSE;
    d = FALSE;
    b = FALSE;
    a = FALSE;
    if (c->state != 0xa && c->state != 0xb) a = TRUE;
    if (a && c->localPort == W41_SWAP16(*(u16 *)(tcp + 2))) b = TRUE;
    if (b && c->remotePort == W41_SWAP16(*(u16 *)tcp)) d = TRUE;
    if (d && c->remoteIp == W41_IPADDR(ip, 0xc)) r = TRUE;
    return r;
}

CPSSoc *find_socket(u8 *ip, u8 *tcp) {
    CPSSoc *c;
    W41Sock_find_socket *s;
    for (s = (*(UnkStruct_02129724_find_socket *)&OSi_ThreadInfo).list; s != 0; s = s->next) {
        c = s->pcb;
        if (c != 0 && c->owner != 0 && check_socket(ip, tcp, c)) return c;
    }
    return 0;
}

void parse_mss(u8 *tcp, CPSSoc *c) {
    s32 n;
    u8 *p;
    u32 len;
    c->peerMss = 0x218;
    n = (s32)(tcp[12] & 0xf0) / 4 - 20;
    p = tcp + 20;
    while (n-- > 0) {
        switch (*p++) {
        case 0:
            return;
        case 1:
            break;
        case 2:
            if (n <= 2) return;
            if (*p != 4) return;
            n -= 3;
            c->peerMss = (p[1] << 8) | p[2];
            p += 3;
            break;
        case 4:
            if (n <= 0) return;
            if (*p != 2) return;
            c->isSackPermitted = 1;
            p++;
            n--;
            break;
        default:
            if (n <= 0) return;
            len = *p;
            if (len < 2) return;
            len--;
            n -= len;
            p += len;
            break;
        }
    }
}

s32 no_need_inq(void) {
    s32 t0 = ((s32 (*)())get_targetip)();
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = (s32)inq_arpcache(t0);
    return t1;
}

void tcp_send_handshake(CPSSoc *c, s32 flags) {
    if (((s32 (*)(u32))no_need_inq)(c->remoteIp) != 0 || (*(UnkStruct_02129724_tcp_send_handshake *)&OSi_ThreadInfo).f4 != tcpip_thread) {
        ((void (*)(s32, s32, CPSSoc *, s32))send_tcp)(0, 0, c, flags);
    } else {
        send_arprequest(get_targetip(c->remoteIp));
    }
}

void tck_send_ack(CPSSoc *c, s32 mode) {
    if (mode != 2) {
        if (c->recvAcked == c->recvNext && c->advertisedWindow == (u16)(c->recvBufferSize - c->recvLength)) return;
        if (mode != 1) {
            c->delayedAckCount++;
            if (c->delayedAckCount < 2 && ((u32 (*)(void))OS_GetTick)() - c->ackTime < 0x1991b) {
                send_delayed_acks();
                return;
            }
        }
    }
    tcp_send_handshake(c, 0x10);
}

void tck_send_finack(s32 p0) {
    tcp_send_handshake((CPSSoc *)p0, 0x11);
}

void tcp_send_rst(u8 *ip, u8 *tcp, s32 len) {
    W41Pcb *c = &tmpsoc;
    u8 fl;
    MI_CpuFill8(c, 0, 0xa0);
    c->lport = W41_SWAP16(*(u16 *)(tcp + 2));
    c->rport = W41_SWAP16(*(u16 *)tcp);
    c->ip = W41_IPADDR(ip, 0xc);
    fl = tcp[13];
    if (fl & 0x10) {
        c->ack = W41_IPADDR(tcp, 8);
        tcp_send_handshake((CPSSoc *)c, 4);
    } else {
        c->ack = 0;
        c->rcvnxt = len + W41_IPADDR(tcp, 4);
        if (fl & 3) c->rcvnxt++;
        tcp_send_handshake((CPSSoc *)c, 0x14);
    }
}

void dt_syn_LISTEN(u8 *ip, u8 *tcp, CPSSoc *c) {
    c->state = 3;
    c->stateTime = (u32)(OS_GetTick() >> 16);
    c->localIp = W41_IPADDR(ip, 0x10);
    c->remotePort = W41_SWAP16(*(u16 *)tcp);
    c->remoteIp = W41_IPADDR(ip, 0xc);
    c->recvNext = W41_IPADDR(tcp, 4) + 1;
    parse_mss(tcp, c);
    tcp_send_handshake(c, 0x12);
}

BOOL find_specific_socket(u8 *ip, u8 *tcp, s32 len) {
    CPSSoc *c = find_socket(ip, tcp);
    if (c != 0) {
        if (c->state == 1) {
            dt_syn_LISTEN(ip, tcp, c);
        } else if (c->state == 3) {
            c->sendNext--;
            dt_syn_LISTEN(ip, tcp, c);
        } else {
            tcp_send_rst(ip, tcp, len);
        }
        return TRUE;
    }
    return FALSE;
}

void dt_syn(u8 *ip, u8 *tcp, s32 len) {
    CPSSoc *c;
    if (valid_IP(W41_IPADDR(ip, 0xc), W41_IPADDR(ip, 0x10)) == 0) return;
    if (find_specific_socket(ip, tcp, len)) return;
    c = check_listener(ip, tcp);
    if (c != 0) {
        dt_syn_LISTEN(ip, tcp, c);
        return;
    }
    OS_YieldThread();
    c = check_listener(ip, tcp);
    if (c != 0) dt_syn_LISTEN(ip, tcp, c);
}

void dt_synack(u8 *ip, u8 *tcp, s32 len) {
    CPSSoc *c = find_socket(ip, tcp);
    if (c == 0 || c->state != 2) {
        tcp_send_rst(ip, tcp, len);
        return;
    }
    OS_YieldThread();
    c->recvNext = W41_IPADDR(tcp, 4) + 1;
    c->sendAcked = W41_IPADDR(tcp, 8);
    c->peerWindow = W41_SWAP16(*(u16 *)(tcp + 0xe));
    parse_mss(tcp, c);
    tck_send_ack(c, 2);
    c->state = 4;
    if (c->waitReason == 1) {
        c->waitReason = 0;
        OS_WakeupThreadDirect((u8 *)(u32)c->owner);
    }
}

void sack_mark_newest(CPSSoc *c, s32 idx) {
    s32 i;
    u32 max = 0;
    for (i = 0; i < 3 && c->sack[i].start != 0; i++) {
        if (max < c->sack[i].age) max = c->sack[i].age;
    }
    c->sack[idx].age = max + 1;
}

void sack_merge_blocks(W41Pcb *c) {
    s32 i;
again:
    if (c->seg[0].start != 0 && c->got >= c->seg[0].start) {
        c->rcvnxt += c->seg[0].start + c->seg[0].len - c->got;
        c->got = c->seg[0].start + c->seg[0].len;
        c->seg[0].start = 0;
        sack_compact_blocks(c);
    }
    for (i = 0; i < 3; i++) {
        if (c->seg[i].start != 0 && c->seg[i + 1].start != 0 &&
            c->seg[i].start + c->seg[i].len >= c->seg[i + 1].start) {
            c->seg[i].len = c->seg[i + 1].start + c->seg[i + 1].len - c->seg[i].start;
            c->seg[i + 1].start = 0;
            sack_compact_blocks(c);
            goto again;
        }
    }
}

void sack_compact_blocks(W41Pcb *c) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (c->seg[i].start == 0) {
            c->seg[i] = c->seg[i + 1];
            c->seg[i + 1].start = 0;
        }
    }
}

void sack_insert_block(W41Pcb *c, s32 idx) {
    s32 i;
    for (i = 2; i >= idx; i--) {
        c->seg[i + 1] = c->seg[i];
    }
    c->seg[idx].start = 0;
}

void dt_ack(u8 *ip, u8 *tcp, u32 len) {
    s32 en;
    s32 i;
    W41Pcb *c;
    u8 fl;
    u32 seq;
    u32 off;
    u32 end;
    u32 e;
    u32 ack;
    BOOL full;

    c = (W41Pcb *)find_socket(ip, tcp);

    if (c == 0) {
        tcp_send_rst(ip, tcp, len);
        return;
    }
    fl = tcp[13];
    ack = W41_IPADDR(tcp, 8);
    if ((s32)(ack - c->sndnxt) > 0) c->sndnxt = ack;
    seq = W41_IPADDR(tcp, 4);
    en = OS_DisableInterrupts();
    if (c->type == 4 && c->rcvnxt != seq) {
        off = c->got + seq - c->rcvnxt;
        if (c->got < off && off < c->cap) {
            if (len > c->cap - off) len = c->cap - off;
            if (len != 0) {

                for (i = 0; i < 4; i++) {
                    W41Pcb *q = (W41Pcb *)((u8 *)c + i * 12);
                    for (;;) {
                        if (q->seg[0].start == 0) {
                            ((void (*)(const void *, void *, u32))MI_CpuCopy)(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + off, len);
                            c->seg[i].start = off;
                            c->seg[i].len = len;
                            sack_mark_newest((CPSSoc *)c, i);
                            sack_merge_blocks(c);
                            goto done;
                        }
                        e = q->seg[0].start + q->seg[0].len;
                        if (off < q->seg[0].start && q->seg[0].start <= off + len) {
                            ((void (*)(const void *, void *, u32))MI_CpuCopy)(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + off, c->seg[i].start - off);
                            c->seg[i].len += c->seg[i].start - off;
                            c->seg[i].start = off;
                            sack_mark_newest((CPSSoc *)c, i);
                            sack_merge_blocks(c);
                            goto done;
                        }
                        if (off <= e && e < off + len) {
                            end = off + len - e;
                            ((void (*)(const void *, void *, u32))MI_CpuCopy)(tcp + ((u32)(tcp[12] & 0xf0) >> 2) + e - off, c->buf + e, end);
                            c->seg[i].len += end;
                            sack_merge_blocks(c);
                            sack_mark_newest((CPSSoc *)c, i);
                            goto done;
                        }
                        if (q->seg[0].start <= off && off + len <= e) goto done;
                        if (off >= q->seg[0].start) break;
                        sack_insert_block(c, i);
                    }
                }
            }
        }
    done:
        OS_RestoreInterrupts(en);
        tck_send_ack((CPSSoc *)c, 2);
        return;
    }
    c->f38 = W41_SWAP16(*(u16 *)(tcp + 14));
    switch (c->type) {
    case 0:
    case 2:
        OS_RestoreInterrupts(en);
        tcp_send_rst(ip, tcp, len);
        break;
    case 3:
        c->type = 4;
        if (c->state == 1) {
            c->state = 0;
            OS_WakeupThreadDirect((u8 *)c->owner);
        }
        if (len == 0) {
            OS_RestoreInterrupts(en);
            break;
        }
    case 4:
        c->f40++;
        if (len > c->cap - c->got) {
            len = c->cap - c->got;
            full = FALSE;
        } else {
            full = TRUE;
        }
        if (len != 0) {
            if (c->seg[0].start != 0 && c->seg[0].start <= c->got + len) {
                if (!(fl & 1)) {
                    ((void (*)(const void *, void *, u32))MI_CpuCopy)(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, c->seg[0].start - c->got);
                    len = c->seg[0].start + c->seg[0].len - c->got;
                } else {
                    ((void (*)(const void *, void *, u32))MI_CpuCopy)(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, len);
                }
                c->seg[0].start = 0;
                sack_compact_blocks(c);
            } else {
                ((void (*)(const void *, void *, u32))MI_CpuCopy)(tcp + ((u32)(tcp[12] & 0xf0) >> 2), c->buf + c->got, len);
            }
            c->got += len;
            c->rcvnxt += len;
            sack_merge_blocks(c);
            if (c->state == 2) {
                c->state = 0;
                OS_WakeupThreadDirect((u8 *)c->owner);
            }
        }
        if (full && (fl & 1)) {
            c->rcvnxt++;
            c->type = 6;
            OS_RestoreInterrupts(en);
            tck_send_finack((s32)c);
            if (len == 0 && c->state == 2) {
                c->state = 0;
                OS_WakeupThreadDirect((u8 *)c->owner);
            }
        } else {
            OS_RestoreInterrupts(en);
            if (len != 0) tck_send_ack((CPSSoc *)c, 0);
        }
        break;
    case 7:
    case 8:
        if (fl & 1) {
            c->rcvnxt += len + 1;
            OS_RestoreInterrupts(en);
            tck_send_ack((CPSSoc *)c, 2);
            c->type = 0;
            if (c->state == 2) {
                c->state = 0;
                OS_WakeupThreadDirect((u8 *)c->owner);
            }
        } else {
            c->type = 8;
            OS_RestoreInterrupts(en);
            if (len != 0) {
                c->rcvnxt += len;
                tck_send_ack((CPSSoc *)c, 2);
            }
        }
        break;
    case 6:
    case 9:
        c->type = 0;
        OS_RestoreInterrupts(en);
        if (c->state == 2) {
            c->state = 0;
            OS_WakeupThreadDirect((u8 *)c->owner);
        }
        break;
    default:
        OS_RestoreInterrupts(en);
        if (fl & 1) c->rcvnxt++;
        tck_send_ack((CPSSoc *)c, 2);
        break;
    }
    OS_YieldThread();
}

void dt_fin(u8 *ip, u8 *tcp, s32 len) {
    CPSSoc *c = find_socket(ip, tcp);
    s32 en;
    if (c == 0) return;
    en = OS_DisableInterrupts();
    switch (c->state) {
    case 7:
        c->recvNext++;
        c->state = 9;
        OS_RestoreInterrupts(en);
        tck_send_ack(c, 2);
        return;
    case 8:
        c->recvNext++;
        OS_RestoreInterrupts(en);
        tck_send_ack(c, 2);
        c->state = 0;
        if (c->waitReason == 2) {
            c->waitReason = 0;
            OS_WakeupThreadDirect((u8 *)(u32)c->owner);
        }
        return;
    case 4:
        c->recvNext++;
        c->state = 6;
        OS_RestoreInterrupts(en);
        tck_send_finack((s32)c);
        return;
    default:
        OS_RestoreInterrupts(en);
        tcp_send_rst(ip, tcp, len);
        return;
    }
}

void dt_rst(void) {
    s32 t0 = ((s32 (*)())find_socket)();
    if (t0 != 0) {
        OS_YieldThread();
        *(u8 *)((u8 *)t0 + 0x8) = 0;
        if ((u32)(*(u32 *)((u8 *)t0 + 0x4) - 0x1) <= (u32)1) {
            *(u32 *)((u8 *)t0 + 0x4) = 0;
            ((s32 (*)())OS_WakeupThreadDirect)(*(u32 *)t0, 0);
        }
    }
}

void dispatch_tcp(u8 *ip, u8 *tcp, u32 len) {
    u8 fl;
    if (len < 20) return;
    if ((tcp[12] & 0xf0) < 0x50) return;
    if (len < ((u32)(tcp[12] & 0xf0) >> 2)) return;
    if (check_tcpudpsum((s32)tcp, len, (s32)ip, 6) != 0) return;
    len -= (u32)(tcp[12] & 0xf0) >> 2;
    fl = tcp[13];
    switch (fl & 0x17) {
    case 2:
        if (fl & 0x28) return;
        dt_syn(ip, tcp, len);
        return;
    case 0x12:
        if (fl & 0x28) return;
        dt_synack(ip, tcp, len);
        return;
    case 0x10:
    case 0x11:
        dt_ack(ip, tcp, len);
        return;
    case 1:
        dt_fin(ip, tcp, len);
        return;
    default:
        if (fl & 4) {
            ((void (*)(u8 *, u8 *))dt_rst)(ip, tcp);
            return;
        }
        tcp_send_rst(ip, tcp, len);
        return;
    }
}

void dispatch_udp(W68IpHdr_dispatch_udp *ip, W68UdpHdr *udp, u32 len) {
    u32 en;
    W68UdpSock *s;
    W68UdpCb *cb;
    if (len < 8 || (udp->csum != 0 && check_tcpudpsum((s32)udp, len, (s32)ip, 0x11) != 0)) {
        return;
    }
    en = OS_DisableInterrupts();
    for (s = (*(W68SockList *)&OSi_ThreadInfo).head; s != NULL; s = s->next) {
        cb = s->cb;
        if (cb != NULL && cb->f0 != NULL && cb->type == 0xa && cb->lport == W68_NTOHS(udp->dport) &&
            (cb->rport == 0 || cb->rport == W68_NTOHS(udp->sport)) &&
            (cb->raddr == 0 || cb->raddr == 0xffffffff ||
             cb->raddr == (((u32)W68_NTOHS(ip->src[0]) << 16) | W68_NTOHS(ip->src[1])))) {
            cb->laddr = ((u32)W68_NTOHS(ip->dst[0]) << 16) | W68_NTOHS(ip->dst[1]);
            if (cb->raddr == 0) {
                cb->raddr = ((u32)W68_NTOHS(ip->src[0]) << 16) | W68_NTOHS(ip->src[1]);
                cb->rport = W68_NTOHS(udp->sport);
            }
            if (cb->rlen == 0) {
                len -= 8;
                if (len > cb->bufsize) {
                    cb->rlen = cb->bufsize;
                } else {
                    cb->rlen = len;
                }
                ((void (*)(const void *, void *, u32))MI_CpuCopy)((u8 *)udp + 8, cb->buf, cb->rlen);
                if (cb->f4 == 3) {
                    cb->f4 = 0;
                    OS_WakeupThreadDirect(cb->f0);
                } else if (cb->recv != NULL && cb->recv(cb->buf, cb->rlen, cb)) {
                    cb->rlen = 0;
                }
            }
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

#define SW16(x) ((u16)(((x) >> 8) | ((x) << 8)))

u8 *check_frag(u8 *ip, BOOL *done) {
    UnkStruct_021225d0 *f = 0;
    UnkStruct_021225d0 *p;
    u32 i;
    u16 id;
    u32 src;
    u32 flags;
    u32 dlen;
    u32 off;
    u32 hl;
    u32 end;
    u32 boff;
    u32 n;
    u32 total;
    u8 *hdr;

    *done = 0;
    flags = SW16(*(u16 *)(ip + 6));
    if (!(flags & 0x3fff)) return ip;
    hl = (ip[0] & 0xf) << 2;
    id = *(u16 *)(ip + 4);
    src = ((u32)SW16(*(u16 *)(ip + 0xc)) << 16) | SW16(*(u16 *)(ip + 0xe));
    for (i = 0, p = (UnkStruct_021225d0 *)fragtable; i < 8; i++, p++) {
        if (p->count != 0 && p->src == src && p->id == id) break;
        if (p->count == 0 && f == 0) f = p;
    }
    dlen = SW16(*(u16 *)(ip + 2)) - hl;
    off = flags & 0x1fff;
    boff = off << 3;
    end = dlen + boff;
    if (i == 8) {
        if (f == 0 || end > 0x1000) return 0;
        p = f;
        f->buf = (*(UnkStruct_02121dd8_bb010 *)&wfailed).alloc(hl + 0x1000 + 0xe);
        if (f->buf == 0) return 0;
        f->src = src;
        f->id = id;
        f->total = 0;
        f->time = (u32)(OS_GetTick() >> 16);
        f->data = f->buf + 0xe + hl;
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(ip, f->buf + 0xe, hl);
    }
    if (p->count == 8 || end > 0x1000) {
        p->count = 0;
        (*(UnkStruct_02121dd8_bb010 *)&wfailed).free(p->buf);
        return 0;
    }
    n = off + ((dlen + 7) >> 3);
    if (!(flags & 0x2000)) {
        p->len = end;
        p->total = n;
    }
    p->start[p->count] = off;
    p->end[p->count] = n;
    p->count++;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(ip + hl, p->data + boff, dlen);
    total = p->total;
    if (total == 0) return 0;
    src = 0;
    for (flags = 0; flags < p->count;) {
        if (p->start[flags] <= src && src < p->end[flags]) {
            src = p->end[flags];
            flags = 0;
        } else {
            flags++;
        }
    }
    if (src < total) return 0;
    hdr = p->buf + 0xe;
    *(u16 *)(hdr + 2) = SW16((u16)(p->len + ((hdr[0] & 0xf) << 2)));
    p->count = 0;
    *done = 1;
    return hdr;
}

static inline u16 sw16(u16 x) { return (u16)((x >> 8) | (x << 8)); }
static inline u32 ipa(u8 *p) { return ((u32)sw16(*(u16 *)p) << 16) | sw16(*(u16 *)(p + 2)); }

void dispatch_ip(u8 *p, u32 len) {
    BOOL done;
    u32 hl;
    u32 tot;
    u8 proto;
    if (ipa(p + 0x10) != ipa(p + 0xc)) {
        if (len < 0x14) return;
        hl = p[0] & 0xf;
        if ((s32)hl < 5) return;
        tot = sw16(*(u16 *)(p + 2));
        if ((s32)tot < (s32)(hl * 4)) return;
        if (len < tot) return;
        if (!ip_isme(ipa(p + 0x10))) return;
        if (((u32 (*)(u8 *, u32))calc_checksum)(p, (p[0] & 0xf) * 4) != 0xffff) return;
        if (wfailed.ip == ipa(p + 0x10))
            reg_arprequest(p - 8, ipa(p + 0xc), 1);
    }
    p = check_frag(p, &done);
    if (p == 0) return;
    hl = (p[0] & 0xf) * 4;
    tot = sw16(*(u16 *)(p + 2)) - hl;
    proto = p[9];
    if (proto == 0x11) {
        dispatch_udp((W68IpHdr_dispatch_udp *)p, (W68UdpHdr *)(p + hl), tot);
    } else if (wfailed.ip != 0) {
        if (proto == 1) dispatch_icmp(p, p + hl, tot);
        else if (proto == 6) dispatch_tcp(p, p + hl, tot);
    }
    if (done) ((W198IpFree *)&wfailed)->free(p - 0xe);
}

void tcpip(void) {
    u32 len;
    u8 *p;
    for (;;) {
        p = receive_packet(&len);
        if (len > 0x22) {
            switch (W41_SWAP16(*(u16 *)(p + 0xc))) {
            case 0x800:
                dispatch_ip(p + 14, len - 14);
                break;
            case 0x806:
                dispatch_arp((W68ArpPkt *)(p + 14), len - 14);
                break;
            }
        }
        throw_packet();
    }
}

#pragma thumb reset

