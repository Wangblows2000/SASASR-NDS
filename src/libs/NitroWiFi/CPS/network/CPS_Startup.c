#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    u64 seed;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
} W68TcpCfg;

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} W68Rand64;

static inline void W68_InitRand64(W68Rand64 *r, u64 seed) {
    r->x = seed;
    r->mul = 0x5d588b656c078965ULL;
    r->add = 0x269ec3ULL;
}

static inline u32 W68_Rand64(W68Rand64 *r, u32 max) {
    r->x = r->mul * r->x + r->add;
    return (u32)(((r->x >> 32) * max) >> 32);
}

typedef struct {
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
    W68Rand64 rng;
} W68TcpState;

extern W68TcpState wfailed;
extern u8 CPSMyMac[];
extern u32 helper_threads_priority;
extern u8 tcpip_thread[];
extern u8 scavenger_thread[];
extern u8 sDelayedAckThread_network[];
extern u8 pool_initialized[];
extern u8 tcpip_stack[];
extern u8 scavenger_stack[];
extern u8 sDelayedAckAlarm_network[];

void OSi_ReferSymbol(void *p);
u64 OS_GetTick(void);
void empty_func(void);
void default_link_is_on(void);
void OS_GetMacAddress(void *p);
void OS_CreateThread(void *th, void (*fn)(void *), void *arg, void *stack, u32 size, u32 prio);
void OS_WakeupThreadDirect(void *th);
void OS_CreateAlarm(void *p);
void tcpip(void *);
void scavenger(void *);
void delayed_ack_proc(void *);

void CPS_Startup(W68TcpCfg *c) {
    void *a;
    void *b;
    OSi_ReferSymbol((void *)0x02000c3c);
    if (c->seed != 0) {
        W68_InitRand64(&wfailed.rng, c->seed);
    } else {
        W68_InitRand64(&wfailed.rng, OS_GetTick());
    }
    if ((a = c->f4) != 0 && (b = c->f8) != 0) {
        wfailed.f14 = a;
        wfailed.f44 = b;
    } else {
        wfailed.f14 = empty_func;
        wfailed.f44 = empty_func;
    }
    wfailed.fc = c->f0;
    if (c->f24 != 0) {
        wfailed.f4 = c->f24;
    } else {
        wfailed.f4 = 0x5b4;
    }
    wfailed.f38 = c->f28;
    wfailed.f24 = c->f2c;
    if (c->fc != 0) {
        wfailed.f28 = c->fc;
    } else {
        wfailed.f28 = empty_func;
    }
    if (c->f10 != 0) {
        wfailed.f18 = c->f10;
    } else {
        wfailed.f18 = default_link_is_on;
    }
    wfailed.f20 = c->f1c;
    wfailed.f5c = c->f20;
    wfailed.f64 = 0;
    wfailed.f60 = 0;
    wfailed.f6 = W68_Rand64(&wfailed.rng, 0xf88) + 0x400;
    OS_GetMacAddress(CPSMyMac);
    wfailed.f1 = 0;
    OS_CreateThread(tcpip_thread, tcpip, 0, pool_initialized, 0x800, helper_threads_priority);
    OS_CreateThread(scavenger_thread, scavenger, 0, tcpip_stack, 0x800, helper_threads_priority);
    OS_WakeupThreadDirect(tcpip_thread);
    OS_WakeupThreadDirect(scavenger_thread);
    OS_CreateAlarm(sDelayedAckAlarm_network);
    OS_CreateThread(sDelayedAckThread_network, delayed_ack_proc, 0, scavenger_stack, 0x800, helper_threads_priority - 1);
}

#pragma thumb reset
