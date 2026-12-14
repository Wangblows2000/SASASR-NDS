#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    void *cb;
    void *param;
} Cb_020a4abc;

typedef struct {
    s32 f0;
    s32 f4;
    char *f8;
    char *fc;
    char *f10;
    char *f14;
    s32 f18;
    u32 f1c;
    u16 f20;
    u8 pad22[2];
    u32 f24;
    u32 f28;
    u16 f2c;
    u16 f2e;
    s32 f30;
    s32 f34;
    void *f38;
} Status_020a4abc;

typedef struct {
    u8 pad0[8];
    s32 *f8;
    Status_020a4abc *fc;
} Prof_020a4abc;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Arg_020a4abc;

typedef struct {
    u8 pad0[0x1b8];
    Cb_020a4abc cb;
    u8 pad1c0[0x5d0 - 0x1c0];
    s32 f5d0;
} Conn_020a4abc;

extern char data_02110230[];
extern char data_021101a0[];
extern char data_021101dc[];
extern char data_0211023c[];
extern char data_02110244[];
extern char data_0211024c[];
extern char data_02110254[];
extern char data_02110260[];
extern char data_0211026c[];
extern char data_02110274[];
extern char data_0211027c[];
extern char data_02110288[];
extern char data_02110294[];
extern char data_021102a0[];
extern char data_021102ac[];
extern char data_021102b8[];
extern char data_021102c4[];

s32 func_0209c0c0(int a);
BOOL func_020abca8(const char *src, const char *key, char *dst, int n);
Prof_020a4abc *func_020a9c94(W97Conn **c, s32 id);
void *func_0209c67c(u32 size);
void func_020e12e0(void *dst, s32 c, u32 n);
void func_020a9efc(void *p);
void *func_0209adf8(s32 a, s32 b, void *cmp);
void func_020a8578(void *p);
void func_0209c69c(void *p);
char *func_0209c140(const char *s);
s32 func_020a5e08(W97Conn **c, Cb_020a4abc cb, void *arg, void *op, s32 type);

#define SWAP32(x) ((((u32)(x) >> 24) & 0xff) | (((u32)(x) >> 8) & 0x0000ff00) | (((u32)(x) << 8) & 0x00ff0000) | (((u32)(x) << 24) & 0xff000000))

#define GETKEY(k) \
    if (!func_020abca8(cmd, k, buf, 0x400)) { \
        func_020abe6c(conn, 1, data_021101a0); \
        func_020a5dac(conn, 3, 1); \
        return 3; \
    }

s32 func_020a4abc(W97Conn **conn, const char *cmd) {
    char buf[0x400];
    Cb_020a4abc cb;
    s32 pid;
    s32 now;
    Conn_020a4abc *c;
    Prof_020a4abc *prof;
    Status_020a4abc *st;
    Arg_020a4abc *arg;
    s32 r;

    c = (Conn_020a4abc *)*conn;
    now = func_0209c0c0(0);
    GETKEY(data_02110230);
    pid = func_020e49ac(buf);
    prof = func_020a9c94(conn, pid);
    if (prof == NULL) {
        func_020abe88(conn, data_021101dc);
        return 1;
    }
    st = prof->fc;
    if (st == NULL) {
        prof->fc = func_0209c67c(sizeof(Status_020a4abc));
        if (prof->fc == NULL) {
            func_020abe88(conn, data_021101dc);
            return 1;
        }
        func_020e12e0(prof->fc, 0, sizeof(Status_020a4abc));
        if (prof->f8 != NULL) {
            prof->fc->f0 = *prof->f8;
            func_020a9efc(prof->f8);
            prof->f8 = NULL;
        } else {
            prof->fc->f0 = c->f5d0++;
        }
        prof->fc->f38 = func_0209adf8(8, 1, func_020a8578);
        st = prof->fc;
        if (st->f38 == NULL) {
            func_020abe88(conn, data_021101dc);
            return 1;
        }
    }
    GETKEY(data_0211023c);
    st->f4 = func_020e49ac(buf);
    GETKEY(data_02110244);
    st->f1c = SWAP32(func_020e49ac(buf));
    GETKEY(data_0211024c);
    st->f20 = func_020e49ac(buf);
    GETKEY(data_02110254);
    st->f24 = SWAP32(func_020e49ac(buf));
    GETKEY(data_02110260);
    st->f28 = SWAP32(func_020e49ac(buf));
    GETKEY(data_0211026c);
    st->f2c = func_020e49ac(buf);
    GETKEY(data_02110274);
    st->f2e = func_020e49ac(buf);
    GETKEY(data_0211027c);
    st->f18 = func_020e49ac(buf);
    func_0209c69c(st->f8);
    st->f8 = NULL;
    GETKEY(data_02110288);
    st->f8 = func_0209c140(buf);
    func_0209c69c(st->fc);
    st->fc = NULL;
    GETKEY(data_02110294);
    st->fc = func_0209c140(buf);
    func_0209c69c(st->f10);
    st->f10 = NULL;
    GETKEY(data_021102a0);
    st->f10 = func_0209c140(buf);
    func_0209c69c(st->f14);
    st->f14 = NULL;
    GETKEY(data_021102ac);
    st->f14 = func_0209c140(buf);
    GETKEY(data_021102b8);
    st->f34 = func_020e49ac(buf);
    GETKEY(data_021102c4);
    st->f30 = func_020e49ac(buf);

    cb = c->cb;
    if (cb.cb != NULL) {
        arg = func_0209c67c(sizeof(Arg_020a4abc));
        if (arg == NULL) {
            func_020abe88(conn, data_021101dc);
            return 1;
        }
        arg->f4 = now;
        arg->f8 = st->f0;
        arg->f0 = pid;
        r = func_020a5e08(conn, cb, arg, NULL, 0);
        if (r != 0)
            return r;
    }
    return 0;
}

#pragma thumb reset
