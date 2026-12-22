#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 fn;
    u32 param;
} Cb_020aa2f4;

typedef void (*CbFn_020aa2f4)(void *conn, void *arg, u32 param);

typedef struct {
    char *buf;
    u8 pad4[0xc];
} Buf_020aa2f4;

typedef struct {
    s32 type;              /* 0x000 */
    s32 sock;              /* 0x004 */
    Buf_020aa2f4 in;       /* 0x008 */
    Buf_020aa2f4 out;      /* 0x018 */
    char s28[0x1f];        /* 0x028 */
    char s47[0x15];        /* 0x047 */
    char s5c[0x33];        /* 0x05c */
    char s8f[0x1f];        /* 0x08f */
    char sae[0x1f];        /* 0x0ae */
    char scd[0x1f];        /* 0x0cd */
    char sec[0x48];        /* 0x0ec */
    s32 f134;              /* 0x134 */
    s32 f138;              /* 0x138 */
    s32 f13c;              /* 0x13c */
    s32 f140;              /* 0x140 */
    s32 f144;              /* 0x144 */
    u32 f148;              /* 0x148 */
    s32 *f14c;             /* 0x14c */
    s32 f150;              /* 0x150 */
} Data_020aa2f4;

typedef struct {
    s32 f0;
    Data_020aa2f4 *data;   /* 0x04 */
    s32 f8;                /* 0x08 */
    Cb_020aa2f4 cb;        /* 0x0c */
    s32 state;             /* 0x14 */
} Op_020aa2f4;

typedef struct {
    u8 pad0[0x198];
    s32 f198;
    s32 f19c;
    s32 f1a0;
    s32 f1a4;
    u8 pad1a8[0x5b8 - 0x1a8];
    s32 f5b8;
    u8 pad5bc[0x608 - 0x5bc];
    s32 f608;
    s32 f60c;
} Conn_020aa2f4;

typedef struct {
    s32 f0;
    s32 num;
    s32 more;
    u8 *list;
} Res_020aa2f4;

typedef struct {
    s32 f0;
    char s4[0x34];
    s32 f38;
} A2_020aa2f4;

typedef struct {
    s32 f0;
    char s4[0x34];
    s32 num;
    char **f3c;
    char **f40;
} A3_020aa2f4;

typedef struct {
    s32 f0;
    s32 f4;
    s32 num;
    u8 *list;
} A4_020aa2f4;

typedef struct {
    s32 f0;
    s32 f4;
} A5_020aa2f4;

typedef struct {
    s32 f0;
    s32 num;
    u8 *list;
} A7_020aa2f4;

typedef struct {
    s32 f0;
    s32 num;
    char **list;
} A8_020aa2f4;

extern char data_021110dc[];
extern char data_021111b4[];
extern char data_021111cc[];
extern char data_021111d0[];
extern char data_021111fc[];
extern char data_02111208[];
extern char data_02111214[];
extern char data_02111220[];
extern char data_02111230[];
extern char data_0211123c[];
extern char data_02111244[];
extern char data_02111254[];
extern char data_0211125c[];
extern char data_02111268[];
extern char data_02111274[];
extern char data_02111280[];
extern char data_02111288[];
extern char data_02111290[];
extern char data_02111298[];
extern char data_021112a4[];
extern char data_021112b0[];
extern char data_021112bc[];
extern char data_021112c4[];
extern char data_021112d0[];
extern char data_021112dc[];
extern char data_021112e4[];
extern char data_021112f0[];
extern char data_02111300[];
extern char data_0211130c[];
extern char data_02111314[];
extern char data_02111318[];
extern char data_02111328[];
extern char data_02111338[];
extern char data_02111344[];
extern char data_0211134c[];
extern char data_02111378[];
extern char data_02111380[];
extern char data_02111388[];
extern char data_0211138c[];
extern char data_02111390[];
extern char data_02111398[];
extern char data_021113a4[];
extern char data_021113b0[];
extern char data_021113bc[];
extern char data_021113c4[];
extern char data_021113ec[];
extern char data_021113f0[];
extern char data_021113f4[];
extern char data_021113fc[];
extern char data_02111404[];
extern char data_02111408[];
extern char data_02111410[];
extern char data_0211141c[];
extern char data_02111420[];
extern char data_02111428[];
extern char data_0211142c[];
extern char data_02111434[];
extern char data_0211143c[];
extern char data_02111440[];
extern char data_02111448[];
extern char data_02111450[];
extern char data_0211145c[];
extern char data_02111464[];
extern char data_02111468[];
extern char data_02120e64[];

u32 func_0209c198(void);
void func_0209c1d4(s32 ms);
void *func_0209c67c(u32 size);
void *func_0209c68c(void *p, u32 size);
void func_0209c69c(void *p);
void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, s32 v);
int func_020a5b34(Conn_020aa2f4 **c, s32 sock, void *buf, s32 *st, s32 a, const char *tag);
int func_020a59c8(Conn_020aa2f4 **c, s32 sock, void *buf, s32 *len, s32 *st, const char *tag);
void func_020a5dac(void *p, u32 a, s32 type);
int func_020a5e08(void *p, Cb_020aa2f4 cb, void *arg, void *op, s32 type);
int func_020aa180(Conn_020aa2f4 **p, const char *s1, const char *s2, const char *s3, const char *s4,
                  const char *s5, s32 v6, s32 v7, s32 v8, u32 v9, u32 v10);
void func_020abc04(char *dst, const char *src, u32 n);
BOOL func_020abc18(void *p, const char *s, s32 n);
BOOL func_020abca8(const char *src, const char *key, char *dst, int n);
int func_020abcf4(void *p, s32 sock, s32 *st);
int func_020abd90(void *p, const char *s, s32 *pos, char *key, char *val);
void func_020abe6c(void *p, int code, const char *msg);
void func_020abe88(void *p, const char *msg);
void func_020abe98(const char *in, char *out);
void func_020e12e0(void *dst, int v, u32 n);
char *func_020e37a0(char *d, const char *s);
s32 func_020e3870(const char *a, const char *b);
char *func_020e3a28(const char *s, const char *sub);
s32 func_020e49ac(const char *s);

int func_020aa2f4(Conn_020aa2f4 **conn, Op_020aa2f4 *op) {
    char key[0x200];
    char val[0x200];
    char enc[0x2d];
    Res_020aa2f4 res;
    s32 cst;
    s32 idx;
    Cb_020aa2f4 cb1;
    s32 len;
    s32 st;
    Cb_020aa2f4 cb8, cb9, cb7, cb6, cb5, cb4, cb3, cb2;
    s32 save;
    BOOL loop;
    Conn_020aa2f4 *ic;
    BOOL stop;
    u8 *m;
    u8 *m9;
    int i;
    Data_020aa2f4 *d;
    int r;
    int done = 0; /* dead store, fixes the slot order of done and i */

    ic = *conn;
    d = op->data;
    /* switch, not ?: -- keeps loop in its own stack slot */
    switch (op->f8) {
    default:
        loop = TRUE;
        break;
    case 0:
        loop = FALSE;
        break;
    }
    if (op->f8 == 0 && func_0209c198() - d->f148 > 60000) {
        d->f144 = 1;
        func_020abe6c(conn, 0xd02, data_021111b4);
        func_020a5dac(conn, 3, 0);
        return 3;
    }
    do {
        r = func_020a5b34(conn, d->sock, &d->out, &st, 1, data_021111cc);
        if (r != 0)
            return r;
        if (op->state == 1) {
            r = func_020abcf4(conn, d->sock, &cst);
            if (r != 0)
                return r;
            if (cst == 4) {
                func_020abe6c(conn, 0xd01, data_021111d0);
                func_020a5dac(conn, 4, 0);
                return 4;
            }
            if (cst != 3)
                goto next;
            if (d->type == 1) {
                func_020a57e0(conn, &d->out, data_021111fc);
                func_020a57e0(conn, &d->out, data_02111208);
                func_020a57fc(conn, &d->out, ic->f198);
                func_020a57e0(conn, &d->out, data_02111214);
                func_020a57fc(conn, &d->out, ic->f1a0);
                func_020a57e0(conn, &d->out, data_02111220);
                func_020a57fc(conn, &d->out, ic->f60c);
                func_020a57e0(conn, &d->out, data_02111230);
                func_020a57fc(conn, &d->out, ic->f1a4);
                if (d->s28[0]) {
                    func_020a57e0(conn, &d->out, data_0211123c);
                    func_020a57e0(conn, &d->out, d->s28);
                }
                if (d->s47[0]) {
                    func_020a57e0(conn, &d->out, data_02111244);
                    func_020a57e0(conn, &d->out, d->s47);
                }
                if (d->s5c[0]) {
                    func_020a57e0(conn, &d->out, data_02111254);
                    func_020a57e0(conn, &d->out, d->s5c);
                }
                if (d->s8f[0]) {
                    func_020a57e0(conn, &d->out, data_0211125c);
                    func_020a57e0(conn, &d->out, d->s8f);
                }
                if (d->sae[0]) {
                    func_020a57e0(conn, &d->out, data_02111268);
                    func_020a57e0(conn, &d->out, d->sae);
                }
                if (d->f134) {
                    func_020a57e0(conn, &d->out, data_02111274);
                    func_020a57fc(conn, &d->out, d->f134);
                }
                if (d->f138 > 0) {
                    func_020a57e0(conn, &d->out, data_02111280);
                    func_020a57fc(conn, &d->out, d->f138);
                }
            } else if (d->type == 2) {
                func_020a57e0(conn, &d->out, data_02111288);
                func_020a57e0(conn, &d->out, data_02111254);
                func_020a57e0(conn, &d->out, d->s5c);
                func_020a57e0(conn, &d->out, data_02111230);
                func_020a57fc(conn, &d->out, ic->f1a4);
            } else if (d->type == 3) {
                func_020a57e0(conn, &d->out, data_02111290);
                func_020a57e0(conn, &d->out, data_02111254);
                func_020a57e0(conn, &d->out, d->s5c);
                func_020abe98(d->scd, enc);
                func_020a57e0(conn, &d->out, data_02111298);
                func_020a57e0(conn, &d->out, enc);
                func_020a57e0(conn, &d->out, data_02111220);
                func_020a57fc(conn, &d->out, ic->f60c);
                func_020a57e0(conn, &d->out, data_02111230);
                func_020a57fc(conn, &d->out, ic->f1a4);
            } else if (d->type == 4) {
                func_020a57e0(conn, &d->out, data_021112a4);
                func_020a57e0(conn, &d->out, data_02111208);
                func_020a57fc(conn, &d->out, ic->f198);
                func_020a57e0(conn, &d->out, data_02111214);
                func_020a57fc(conn, &d->out, ic->f1a0);
                func_020a57e0(conn, &d->out, data_021112b0);
                func_020a57fc(conn, &d->out, d->f13c);
            } else if (d->type == 5) {
                func_020a57e0(conn, &d->out, data_021112bc);
                func_020a57e0(conn, &d->out, data_0211123c);
                func_020a57e0(conn, &d->out, d->s28);
                func_020a57e0(conn, &d->out, data_02111254);
                func_020a57e0(conn, &d->out, d->s5c);
                func_020a57e0(conn, &d->out, data_02111230);
                func_020a57fc(conn, &d->out, ic->f1a4);
                func_020abe98(d->scd, enc);
                func_020a57e0(conn, &d->out, data_02111298);
                func_020a57e0(conn, &d->out, enc);
            } else if (d->type == 6) {
                func_020a57e0(conn, &d->out, data_021112c4);
                func_020a57e0(conn, &d->out, data_0211123c);
                func_020a57e0(conn, &d->out, d->s28);
                func_020a57e0(conn, &d->out, data_02111254);
                func_020a57e0(conn, &d->out, d->s5c);
                func_020abe98(d->scd, enc);
                func_020a57e0(conn, &d->out, data_02111298);
                func_020a57e0(conn, &d->out, enc);
                func_020a57e0(conn, &d->out, data_021112d0);
                func_020a57fc(conn, &d->out, ic->f608);
                func_020a57e0(conn, &d->out, data_02111220);
                func_020a57fc(conn, &d->out, ic->f60c);
                func_020a57e0(conn, &d->out, data_02111244);
                func_020a57e0(conn, &d->out, d->s47);
                if (d->sec[0]) {
                    func_020a57e0(conn, &d->out, data_021112dc);
                    func_020a57e0(conn, &d->out, d->sec);
                }
                func_020a57e0(conn, &d->out, data_02111230);
                func_020a57fc(conn, &d->out, ic->f1a4);
            } else if (d->type == 7) {
                func_020a57e0(conn, &d->out, data_021112e4);
                func_020a57e0(conn, &d->out, data_02111208);
                func_020a57fc(conn, &d->out, ic->f198);
                func_020a57e0(conn, &d->out, data_02111214);
                func_020a57fc(conn, &d->out, ic->f1a0);
                func_020a57e0(conn, &d->out, data_02111220);
                func_020a57fc(conn, &d->out, ic->f60c);
            } else if (d->type == 9) {
                func_020a57e0(conn, &d->out, data_021112f0);
                func_020a57e0(conn, &d->out, data_02111208);
                func_020a57fc(conn, &d->out, ic->f198);
                func_020a57e0(conn, &d->out, data_02111214);
                func_020a57fc(conn, &d->out, ic->f1a0);
                func_020a57e0(conn, &d->out, data_02111300);
                func_020a57fc(conn, &d->out, d->f150);
                func_020a57e0(conn, &d->out, data_0211130c);
                if (d->f14c) {
                    func_020a57fc(conn, &d->out, d->f14c[0]);
                    for (i = 1; i < d->f150; i++) {
                        func_020a57e0(conn, &d->out, data_02111314);
                        func_020a57fc(conn, &d->out, d->f14c[i]);
                    }
                }
                func_020a57e0(conn, &d->out, data_02111220);
                func_020a57fc(conn, &d->out, ic->f60c);
            } else if (d->type == 8) {
                func_020a57e0(conn, &d->out, data_02111318);
                func_020a57e0(conn, &d->out, data_02111328);
                func_020a57e0(conn, &d->out, d->s47);
                func_020a57e0(conn, &d->out, data_02111220);
                func_020a57fc(conn, &d->out, ic->f60c);
            }
            func_020a57e0(conn, &d->out, data_02111338);
            func_020a57e0(conn, &d->out, data_02120e64);
            func_020a57e0(conn, &d->out, data_02111344);
            op->state = 4;
        } else if (op->state == 4) {
            r = func_020a59c8(conn, d->sock, &d->in, &len, &st, data_021111cc);
            if (r != 0) {
                if (r != 3)
                    return r;
                func_020abe6c(conn, 0xd01, data_0211134c);
                func_020a5dac(conn, 3, 0);
                return 3;
            }
            if (op->f8 && func_0209c198() - d->f148 > 60000) {
                d->f144 = 1;
                func_020abe6c(conn, 0xd02, data_021111b4);
                func_020a5dac(conn, 3, 0);
                return 3;
            }
            if (func_020e3a28(d->in.buf, data_02111344) == 0)
                goto next;
            done = 0;
            idx = 0;
            op->state = 5;
            if (func_020abc18(conn, d->in.buf, 1)) {
                d->f144 = 1;
                return 4;
            }
            if (d->type == 1) {
                s32 more;
                res.f0 = 0;
                res.num = 0;
                res.list = 0;
                res.more = 0x601;
                do {
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_02111378) == 0) {
                        r = func_020abd90(conn, d->in.buf, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (func_020e3870(key, data_02111380) == 0 && func_020e3870(val, data_02111388) != 0)
                            res.more = 0x600;
                        done = 1;
                    } else if (func_020e3870(key, data_0211138c) == 0) {
                        u8 *p;
                        res.num++;
                        p = func_0209c68c(res.list, res.num * 0xac);
                        res.list = p;
                        if (p == 0) {
                            func_020abe88(conn, data_021110dc);
                            return 1;
                        }
                        m = p + (res.num - 1) * 0xac;
                        func_020e12e0(m, 0, 0xac);
                        *(s32 *)m = func_020e49ac(val);
                        stop = FALSE;
                        do {
                            save = idx;
                            r = func_020abd90(conn, d->in.buf, &idx, key, val);
                            if (r != 0)
                                return r;
                            if (func_020e3870(key, data_02111390) == 0)
                                func_020abc04((char *)m + 4, val, 0x1f);
                            else if (func_020e3870(key, data_02111398) == 0)
                                func_020abc04((char *)m + 0x23, val, 0x15);
                            else if (func_020e3870(key, data_021113a4) == 0)
                                func_020abc04((char *)m + 0x38, val, 0x1f);
                            else if (func_020e3870(key, data_021113b0) == 0)
                                func_020abc04((char *)m + 0x57, val, 0x1f);
                            else if (func_020e3870(key, data_021113bc) == 0)
                                func_020abc04((char *)m + 0x76, val, 0x33);
                            else if (func_020e3870(key, data_0211138c) == 0 || func_020e3870(key, data_02111378) == 0) {
                                stop = TRUE;
                                idx = save;
                            }
                        } while (!stop);
                    } else {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                } while (!done);
                more = res.more;
                cb1 = op->cb;
                if (cb1.fn)
                    ((CbFn_020aa2f4)cb1.fn)(conn, &res, cb1.param);
                if (more == 0x600 && res.more == 0x600) {
                    r = func_020aa180(conn, d->s28, d->s47, d->s5c, d->s8f, d->sae, d->f134, res.num + d->f138,
                                      op->f8, op->cb.fn, op->cb.param);
                    if (r != 0)
                        return r;
                }
                func_0209c69c(res.list);
                res.list = 0;
            } else if (d->type == 2) {
                A2_020aa2f4 *a;
                cb2 = op->cb;
                if (cb2.fn) {
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_021113ec) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    a = func_0209c67c(0x3c);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    func_020abc04(a->s4, d->s5c, 0x33);
                    if (val[0] == '0')
                        a->f38 = 0;
                    else
                        a->f38 = 1;
                    r = func_020a5e08(conn, cb2, a, op, 0);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 3) {
                A3_020aa2f4 *a;
                cb3 = op->cb;
                if (cb3.fn) {
                    a = func_0209c67c(0x44);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    func_020e37a0(a->s4, d->s5c);
                    a->num = 0;
                    a->f3c = 0;
                    a->f40 = 0;
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_021113f0) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    do {
                        r = func_020abd90(conn, d->in.buf, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (func_020e3870(key, data_02111390) == 0) {
                            char **pp;
                            char *s;
                            pp = func_0209c68c(a->f3c, (a->num + 1) * 4);
                            if (pp == 0) {
                                func_020abe88(conn, data_021110dc);
                                return 1;
                            }
                            a->f3c = pp;
                            s = func_0209c67c(0x1f);
                            if (s == 0) {
                                func_020abe88(conn, data_021110dc);
                                return 1;
                            }
                            a->f3c[a->num] = s;
                            func_020abc04(a->f3c[a->num], val, 0x1f);
                            a->num++;
                        } else if (func_020e3870(key, data_02111398) == 0) {
                            if (a->num > 0) {
                                char **pp;
                                char *s;
                                pp = func_0209c68c(a->f40, a->num * 4);
                                if (pp == 0) {
                                    func_020abe88(conn, data_021110dc);
                                    return 1;
                                }
                                a->f40 = pp;
                                s = func_0209c67c(0x15);
                                if (s == 0) {
                                    func_020abe88(conn, data_021110dc);
                                    return 1;
                                }
                                a->f40[a->num - 1] = s;
                                func_020abc04(a->f40[a->num - 1], val, 0x15);
                            }
                        } else if (func_020e3870(key, data_021113f4) == 0) {
                            done = 1;
                        } else {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = func_020a5e08(conn, cb3, a, op, 3);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 4) {
                A4_020aa2f4 *a;
                cb4 = op->cb;
                if (cb4.fn) {
                    a = func_0209c67c(0x10);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f4 = d->f13c;
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    do {
                        r = func_020abd90(conn, d->in.buf, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (func_020e3870(key, data_021113fc) == 0) {
                            done = 1;
                        } else if (func_020e3870(key, data_02111404) == 0) {
                            u8 *p;
                            u8 *m;
                            a->num++;
                            p = func_0209c68c(a->list, a->num * 0x128);
                            a->list = p;
                            if (p == 0) {
                                func_020abe88(conn, data_021110dc);
                                return 1;
                            }
                            m = p + (a->num - 1) * 0x128;
                            func_020e12e0(m, 0, 0x128);
                            *(s32 *)(m + 0x24) = 1;
                            *(s32 *)m = func_020e49ac(val);
                            stop = FALSE;
                            do {
                                save = idx;
                                r = func_020abd90(conn, d->in.buf, &idx, key, val);
                                if (r != 0)
                                    return r;
                                if (func_020e3870(key, data_02111408) == 0)
                                    func_020abc04((char *)m + 0x28, val, 0x100);
                                else if (func_020e3870(key, data_02111390) == 0)
                                    func_020abc04((char *)m + 4, val, 0x1f);
                                if (func_020e3870(key, data_02111410) == 0)
                                    *(s32 *)(m + 0x24) = func_020e49ac(val);
                                else if (func_020e3870(key, data_02111404) == 0 || func_020e3870(key, data_021113fc) == 0) {
                                    stop = TRUE;
                                    idx = save;
                                }
                            } while (!stop);
                        } else {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = func_020a5e08(conn, cb4, a, op, 4);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 5) {
                A5_020aa2f4 *a;
                s32 code;
                cb5 = op->cb;
                if (cb5.fn) {
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_0211141c) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    code = func_020e49ac(val);
                    if (code != 0) {
                        ic->f5b8 = code;
                    } else {
                        if (!func_020abca8(d->in.buf, data_02111420, val, 0x200)) {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                        done = func_020e49ac(val);
                    }
                    a = func_0209c67c(8);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = code;
                    a->f4 = done;
                    r = func_020a5e08(conn, cb5, a, op, 0);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 6) {
                A5_020aa2f4 *a;
                s32 code;
                s32 pid;
                cb6 = op->cb;
                if (cb6.fn) {
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_02111428) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    code = func_020e49ac(val);
                    if (code != 0)
                        ic->f5b8 = code;
                    if (!func_020abca8(d->in.buf, data_02111420, val, 0x200)) {
                        if (code == 0) {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                        pid = 0;
                    } else {
                        pid = func_020e49ac(val);
                    }
                    a = func_0209c67c(8);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = code;
                    a->f4 = pid;
                    r = func_020a5e08(conn, cb6, a, op, 0);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 7) {
                A7_020aa2f4 *a;
                cb7 = op->cb;
                if (cb7.fn) {
                    a = func_0209c67c(0xc);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_0211142c) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    do {
                        r = func_020abd90(conn, d->in.buf, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (func_020e3870(key, data_02111434) == 0) {
                            done = 1;
                        } else if (func_020e3870(key, data_0211143c) == 0) {
                            u8 *p;
                            p = func_0209c68c(a->list, (a->num + 1) * 0xac);
                            if (p == 0) {
                                func_020abe88(conn, data_021110dc);
                                return 1;
                            }
                            a->list = p;
                            m = p + a->num * 0xac;
                            func_020e12e0(m, 0, 0xac);
                            a->num++;
                            *(s32 *)m = func_020e49ac(val);
                            stop = FALSE;
                            do {
                                save = idx;
                                r = func_020abd90(conn, d->in.buf, &idx, key, val);
                                if (r != 0)
                                    return r;
                                if (func_020e3870(key, data_02111390) == 0)
                                    func_020abc04((char *)m + 4, val, 0x1f);
                                else if (func_020e3870(key, data_02111398) == 0)
                                    func_020abc04((char *)m + 0x23, val, 0x15);
                                else if (func_020e3870(key, data_02111440) == 0)
                                    func_020abc04((char *)m + 0x38, val, 0x1f);
                                else if (func_020e3870(key, data_02111448) == 0)
                                    func_020abc04((char *)m + 0x57, val, 0x1f);
                                else if (func_020e3870(key, data_021113bc) == 0)
                                    func_020abc04((char *)m + 0x76, val, 0x33);
                                else if (func_020e3870(key, data_0211143c) == 0 || func_020e3870(key, data_02111434) == 0) {
                                    stop = TRUE;
                                    idx = save;
                                }
                            } while (!stop);
                        } else {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = func_020a5e08(conn, cb7, a, op, 8);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 9) {
                A7_020aa2f4 *a;
                cb9 = op->cb;
                if (cb9.fn) {
                    a = func_0209c67c(0xc);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_02111450) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    do {
                        r = func_020abd90(conn, d->in.buf, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (func_020e3870(key, data_0211145c) == 0) {
                            done = 1;
                        } else if (func_020e3870(key, data_0211143c) == 0) {
                            u8 *p;
                            u8 *q;
                            u32 n;
                            p = func_0209c68c(a->list, (a->num + 1) * 0x1c);
                            if (p == 0) {
                                func_020abe88(conn, data_021110dc);
                                return 1;
                            }
                            a->list = p;
                            m9 = p + a->num * 0x1c;
                            q = m9;
                            n = 0x1c;
                            do {
                                *q++ = 0;
                            } while (--n);
                            a->num++;
                            *(s32 *)m9 = func_020e49ac(val);
                            stop = FALSE;
                            do {
                                save = idx;
                                r = func_020abd90(conn, d->in.buf, &idx, key, val);
                                if (r != 0)
                                    return r;
                                if (func_020e3870(key, data_02111398) == 0)
                                    func_020abc04((char *)m9 + 4, val, 0x15);
                                else if (func_020e3870(key, data_0211143c) == 0 || func_020e3870(key, data_0211145c) == 0) {
                                    stop = TRUE;
                                    idx = save;
                                }
                            } while (!stop);
                        } else {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = func_020a5e08(conn, cb9, a, op, 0xd);
                    if (r != 0)
                        return r;
                }
            } else if (d->type == 8) {
                A8_020aa2f4 *a;
                cb8 = op->cb;
                if (cb8.fn) {
                    a = func_0209c67c(0xc);
                    if (a == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    a->f0 = 0;
                    a->num = 0;
                    a->list = 0;
                    r = func_020abd90(conn, d->in.buf, &idx, key, val);
                    if (r != 0)
                        return r;
                    if (func_020e3870(key, data_02111464) != 0) {
                        func_020abe6c(conn, 1, data_021113c4);
                        func_020a5dac(conn, 3, 1);
                        return 3;
                    }
                    a->num = func_020e49ac(val);
                    a->list = func_0209c67c(a->num * 4);
                    if (a->list == 0) {
                        func_020abe88(conn, data_021110dc);
                        return 1;
                    }
                    i = 0;
                    done = FALSE;
                    do {
                        r = func_020abd90(conn, d->in.buf, &idx, key, val);
                        if (r != 0)
                            return r;
                        if (func_020e3870(key, data_02111390) == 0) {
                            a->list[i] = func_0209c67c(0x15);
                            if (a->list[i] == 0) {
                                func_020abe88(conn, data_021110dc);
                                return 1;
                            }
                            func_020abc04(a->list[i], val, 0x15);
                            i++;
                        } else if (func_020e3870(key, data_02111468) == 0) {
                            a->num = i;
                            done = TRUE;
                        } else {
                            func_020abe6c(conn, 1, data_021113c4);
                            func_020a5dac(conn, 3, 1);
                            return 3;
                        }
                    } while (!done);
                    r = func_020a5e08(conn, cb8, a, op, 9);
                    if (r != 0)
                        return r;
                }
            }
            d->f144 = 1;
            loop = FALSE;
        }
    next:
        if (loop)
            func_0209c1d4(10);
    } while (loop);
    return 0;
}

#pragma thumb reset
