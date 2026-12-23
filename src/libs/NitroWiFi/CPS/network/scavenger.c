#include <nitro/types.h>
#include <w41/sock.h>

typedef struct {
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
} UnkCtx_020bbbcc;

typedef struct {
    u8 pad0[0x48];
    u32 f48;
    void *f4c;
    u8 pad50[4];
    u32 f54;
    void *f58;
    u8 pad5c[0x44];
} UnkCfg_020bbbcc;

typedef struct {
    u32 f0;
    u8 pad4[6];
    u16 fa;
} UnkEnt_020bbbcc;

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[0x26];
    u32 f2c;
    u8 pad30[4];
    void *f34;
} UnkFrag_020bbbcc;

typedef struct { u8 pad[8]; W41Sock *list; } UnkSys_020bbbcc;

extern UnkCtx_020bbbcc wfailed;
extern UnkCfg_020bbbcc scavenger_soc;
extern u8 scavenger_rcvbuf[];
extern u8 scavenger_sndbuf[];
extern UnkEnt_020bbbcc arpcache[8];
extern UnkSys_020bbbcc OSi_ThreadInfo;
extern UnkFrag_020bbbcc fragtable[8];

void MI_CpuFill8(void *dst, s32 c, u32 n);
void CPS_SocRegister(void *cfg);
void OS_Sleep(s32 ms);
u64 OS_GetTick(void);
void set_fixed_ip(void);
BOOL dhcp_discover_server(void);
BOOL dhcp_request_server(u32 *out, s32 mode);
void reset_network_vars(s32 ev);
BOOL check_ip_conflict(void);
void send_arprequest(u32 ip);
void OS_WakeupThreadDirect(u32 p);
void CPSi_SslPeriodical(u32 t);
void dhcp_release_server(void);
void CPS_SocUnRegister(void);

static inline BOOL Lost_020bbbcc(void)
{
    if (wfailed.check != 0) {
        if (wfailed.check() == 0) {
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
    wfailed.quit = state;
    MI_CpuFill8(&scavenger_soc, 0, 0xa0);
    scavenger_soc.f48 = 0x180;
    scavenger_soc.f4c = scavenger_rcvbuf;
    scavenger_soc.f54 = 0x180;
    scavenger_soc.f58 = scavenger_sndbuf;
    CPS_SocRegister(&scavenger_soc);
    retry = 1;
    renew = 1;
    wfailed.state = 1;
    first = TRUE;
    for (;;) {
        OS_Sleep(1000);
        if (wfailed.quit != 0) {
            break;
        }
        t = (u32)(OS_GetTick() >> 16);
        if (wfailed.poll() != 0) {
            if (--renew == 0) {
                if (wfailed.flags & 1) {
                    if (state == 0) {
                        set_fixed_ip();
                        state = 1;
                    }
                } else {
                    switch (state) {
                    case 0:
                        if (first) {
                            wfailed.state = 2;
                            first = FALSE;
                        }
                        if (!dhcp_discover_server() || (fail = FALSE, !dhcp_request_server(&renew, 0))) {
                            set_fixed_ip();
                            state = 3;
                        } else {
                            if (wfailed.check != 0 && wfailed.check() == 0) {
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
            UnkEnt_020bbbcc *e = &arpcache[i];
            if (arpcache[i].f0 != 0 && (s16)(t - e->fa) > 0x3bd) {
                e->f0 = 0;
            }
        }
        if (wfailed.f2c != 0 && --retry == 0) {
            send_arprequest(wfailed.f2c);
            retry = 0x69;
        }
        {
            W41Sock *s;
            for (s = OSi_ThreadInfo.list; s != 0; s = s->next) {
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
                            OS_WakeupThreadDirect(p->owner);
                        }
                    } else if (ty != 4 && p->state == 2) {
                        p->state = 0;
                        OS_WakeupThreadDirect(p->owner);
                    }
                }
            }
        }
        for (i = 0; i < 8; i++) {
            UnkFrag_020bbbcc *f = &fragtable[i];
            if (f->h4 != 0 && (s32)(t - f->f2c) > 0xef) {
                wfailed.release(f->f34);
                f->h4 = 0;
            }
        }
        CPSi_SslPeriodical(t);
        if (wfailed.tick != 0) {
            wfailed.tick();
        }
    }
    if (!(wfailed.flags & 1) && state != 3) {
        dhcp_release_server();
    }
    CPS_SocUnRegister();
}
#pragma thumb reset
