#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xa4];
    void *ctx;
    u8 pada8[4];
    volatile s16 flags;
    s8 block;
    s8 type;
} W68Sock10;

typedef struct {
    int f0;
    int f4;
} W68SockCnt;

typedef struct {
    u8 pad0[8];
    u32 f8;
} W68Msg10;

extern W68SockCnt data_02121c3c;

int func_020d83fc(void);
void func_020d8410(int en);
int func_020b89bc(int sd);
int func_020b899c(int sd);
void func_020b7000(void *ctx, int x);
W68Msg10 *func_020b6fb4(void (*cb)(void), void *s, int flags);
void func_020b8250(void);
void func_020b7034(W68Sock10 *s, W68Msg10 *m);

static inline BOOL W68_IsOpen(W68Sock10 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(W68Sock10 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int func_020b8174(int sd) {
    W68Sock10 *s = (W68Sock10 *)sd;
    int en;
    W68Msg10 *m;
    if (sd <= 0) {
        return -28;
    }
    en = func_020d83fc();
    if (func_020b89bc(sd)) {
        func_020d8410(en);
        return -26;
    }
    if (func_020b899c(sd)) {
        func_020d8410(en);
        return 0;
    }
    if (!W68_IsOpen(s)) {
        func_020d8410(en);
        return -39;
    }
    if (s->flags & 0x10) {
        func_020d8410(en);
        return -26;
    }
    func_020d8410(en);
    s->flags |= 0x18;
    if (W68_IsStream(s)) {
        func_020b7000(s->ctx, 0);
        data_02121c3c.f0--;
    } else {
        data_02121c3c.f4--;
    }
    m = func_020b6fb4(func_020b8250, s, 1);
    m->f8 = 0;
    func_020b7034(s, m);
    return 0;
}

#pragma thumb reset
