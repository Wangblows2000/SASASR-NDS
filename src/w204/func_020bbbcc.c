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

extern UnkCtx_020bbbcc data_02121dd8;
extern UnkCfg_020bbbcc data_02121f50;
extern u8 data_02122450[];
extern u8 data_021222d0[];
extern UnkEnt_020bbbcc data_02121ef0[8];
extern UnkSys_020bbbcc data_02129724;
extern UnkFrag_020bbbcc data_021225d0[8];

void func_020d5174(void *dst, s32 c, u32 n);
void func_020bb3f0(void *cfg);
void func_020d6ec8(s32 ms);
u64 func_020d7dd8(void);
void func_020bbba8(void);
BOOL func_020bc3b8(void);
BOOL func_020bc3f4(u32 *out, s32 mode);
void func_020b8f88(s32 ev);
BOOL func_020bbb54(void);
void func_020b974c(u32 ip);
void func_020d6da8(u32 p);
void func_020bec14(u32 t);
void func_020bc48c(void);
void func_020bb400(void);

static inline BOOL Lost_020bbbcc(void)
{
    if (data_02121dd8.check != 0) {
        if (data_02121dd8.check() == 0) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

#pragma thumb on
void func_020bbbcc(void)
{
    u32 renew;
    u32 retry;
    BOOL first;
    s32 state;
    u32 t;
    s32 i;
    BOOL fail;

    state = 0;
    data_02121dd8.quit = state;
    func_020d5174(&data_02121f50, 0, 0xa0);
    data_02121f50.f48 = 0x180;
    data_02121f50.f4c = data_02122450;
    data_02121f50.f54 = 0x180;
    data_02121f50.f58 = data_021222d0;
    func_020bb3f0(&data_02121f50);
    retry = 1;
    renew = 1;
    data_02121dd8.state = 1;
    first = TRUE;
    for (;;) {
        func_020d6ec8(1000);
        if (data_02121dd8.quit != 0) {
            break;
        }
        t = (u32)(func_020d7dd8() >> 16);
        if (data_02121dd8.poll() != 0) {
            if (--renew == 0) {
                if (data_02121dd8.flags & 1) {
                    if (state == 0) {
                        func_020bbba8();
                        state = 1;
                    }
                } else {
                    switch (state) {
                    case 0:
                        if (first) {
                            data_02121dd8.state = 2;
                            first = FALSE;
                        }
                        if (!func_020bc3b8() || (fail = FALSE, !func_020bc3f4(&renew, 0))) {
                            func_020bbba8();
                            state = 3;
                        } else {
                            if (data_02121dd8.check != 0 && data_02121dd8.check() == 0) {
                                fail = TRUE;
                            }
                            if (fail) {
                                func_020b8f88(5);
                                func_020bbba8();
                                state = 3;
                            } else {
                                state = 1;
                                if (!func_020bbb54()) {
                                    func_020b8f88(4);
                                    state = 3;
                                }
                            }
                        }
                        break;
                    case 1:
                        if (func_020bc3f4(&renew, 1) == 0 && renew < 0x3c) {
                            state = 2;
                        } else if (Lost_020bbbcc()) {
                            func_020b8f88(5);
                            func_020bbba8();
                            state = 3;
                        } else if (!func_020bbb54()) {
                            func_020b8f88(4);
                            state = 3;
                        }
                        break;
                    case 2:
                        if (func_020bc3f4(&renew, 2)) {
                            fail = Lost_020bbbcc();
                            if (fail) {
                                func_020b8f88(5);
                                func_020bbba8();
                                state = 3;
                            } else {
                                state = 1;
                                if (!func_020bbb54()) {
                                    func_020b8f88(4);
                                    state = 3;
                                }
                            }
                        } else if (renew < 0x3c) {
                            func_020b8f88(3);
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
            func_020b8f88(1);
            state = 0;
            renew = retry;
        }
        for (i = 0; i < 8; i++) {
            UnkEnt_020bbbcc *e = &data_02121ef0[i];
            if (data_02121ef0[i].f0 != 0 && (s16)(t - e->fa) > 0x3bd) {
                e->f0 = 0;
            }
        }
        if (data_02121dd8.f2c != 0 && --retry == 0) {
            func_020b974c(data_02121dd8.f2c);
            retry = 0x69;
        }
        {
            W41Sock *s;
            for (s = data_02129724.list; s != 0; s = s->next) {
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
                            func_020d6da8(p->owner);
                        }
                    } else if (ty != 4 && p->state == 2) {
                        p->state = 0;
                        func_020d6da8(p->owner);
                    }
                }
            }
        }
        for (i = 0; i < 8; i++) {
            UnkFrag_020bbbcc *f = &data_021225d0[i];
            if (f->h4 != 0 && (s32)(t - f->f2c) > 0xef) {
                data_02121dd8.release(f->f34);
                f->h4 = 0;
            }
        }
        func_020bec14(t);
        if (data_02121dd8.tick != 0) {
            data_02121dd8.tick();
        }
    }
    if (!(data_02121dd8.flags & 1) && state != 3) {
        func_020bc48c();
    }
    func_020bb400();
}
#pragma thumb reset
