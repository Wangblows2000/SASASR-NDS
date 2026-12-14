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
extern W233Ctx data_0211dd74;
extern W233Ctx2 data_0211dd94;
extern s32 data_0210d470;

void func_02077bd4(void *p, s32 v, s32 n);
void func_020766b0(W233Req *o);
void func_02076708(s32 e);
void func_02076684(void);
void func_02076a2c(s32 v);
void func_02075b54(void *p);
s32 func_0207800c(void *p);
s32 func_0207693c(void *p);
void func_02078354(s32 ms);
s32 func_020769b8(void *p);
void *func_02075b44(s32 n);
s32 func_02078184(void *p, void *q);
s32 func_02077b28(u32 a, u32 m, u32 g);
void func_020769fc(s32 v, void *p, void *q);
s32 func_02077c5c(s32 a, s32 b, s32 c);
s32 func_02077c58(s32 s, s32 l, s32 o, void *v, s32 n);
u32 func_02077c78(u32 v);
u16 func_02077ca0(u16 v);
s32 func_02077c64(s32 s, void *a, s32 n);
void func_02077c70(s32 s);
s32 func_02077b80(void);
s32 func_0207666c(u32 a, u32 b);
s32 func_02077310(s32 st, void *a, void *b, s32 s);
void func_02077d7c(void *p);
void func_02077d88(s32 s, void *p);
s32 func_02077bf4(s32 n, void *r, void *w, void *e, void *tv);
s32 func_02077be0(s32 s, void *b, s32 n, s32 f, void *from, s32 *fromlen);
u32 func_02077ce0(u16 v);
s32 func_02076a58(s32 st, u32 *buf, s32 *cnt, void *p, s32 s);
s32 func_02076714(void);
s32 func_02076720(W233Req *o);

s32 func_02075c54(W233Req *o) {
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
    func_02077bd4(xb0, 0, 0x18);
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
    func_020766b0(o);
    if ((data_0211dd74.f2c & 1) != 1) {
        func_02076708(0x13);
        o->err = 15;
        func_02076684();
        return -1;
    }
    i = 0;
    func_02076a2c(i);
    wait = p.v[1];
    tries = p.v[0];
    for (;;) {
        if (data_0211dd74.f4 != 0) {
            func_02075b54(data_0211dd74.f4);
            data_0211dd74.f4 = 0;
        }
        if (func_0207800c(&data_0211dd74.f4) == -1) {
            o->err = 15;
            func_02076684();
            return -1;
        }
        r = func_0207693c(data_0211dd74.f4);
        if (r == 4) {
            o->err = 2;
            func_02076684();
            return -1;
        }
        if (r == 0) {
            break;
        }
        if (i >= tries) {
            o->err = 1;
            func_02076684();
            return -1;
        }
        func_02078354(wait);
        i++;
    }
    func_02076a2c(1);
    func_02077bd4(x74, 0, 0x3c);
    if (func_020769b8(x74) != 0) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    if ((data_0211dd74.fc = func_02075b44(0x58)) == 0) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    func_02077bd4(data_0211dd74.fc, 0, 0x58);
    n = p.v[0];
    for (i = 0; i < n; i++) {
        r = func_02078184(x74, data_0211dd74.fc);
        if (r == -1) {
            o->err = 15;
            func_02076684();
            return -1;
        }
        if (r == 0) if (r != 0 || *data_0211dd74.fc == 1) {
            break;
        }
        func_02078354(wait);
    }
    if (i == p.v[0]) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    if (func_02077b28(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        func_02076708(0xc);
        o->err = 15;
        func_02076684();
        return -1;
    }
    func_02076684();
    func_020769fc(3, xb0, o->f110);
    if ((data_0210d470 = func_02077c5c(2, 2, 0)) < 0) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    if (func_02077c58(data_0210d470, 0xffff, 1, &opt, 4) < 0) {
        func_02076708(0xb);
        o->err = 15;
        func_02076684();
        return -1;
    }
    func_02077bd4(&sa, 0, 8);
    sa.family = 2;
    sa.addr = func_02077c78(0xc0a80b65);
    sa.port = func_02077ca0(0x5790);
    if (func_02077c64(data_0210d470, &sa, 8) < 0) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    for (;;) {
        buf = data_0211dd74.f14;
        func_02077bd4(&x60, 0, 0x14);
        x60.f10 = 0xc0a80b65;
        x60.f0 = 0xc0a80b01;
        sec = timeout / 1000;
        usec = timeout % 1000 * 1000;
        for (;;) {
            if (state == 1 && data_0211dd94.f1c != 1) {
                if (data_0210d470 != -1) {
                    func_02077c70(data_0210d470);
                }
                data_0210d470 = -1;
                if (func_02077b80() != 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                if ((data_0211dd74.f4 = func_02075b44(0x58)) == 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                for (;;) {
                    if (data_0211dd74.f4 != 0) {
                        func_02075b54(data_0211dd74.f4);
                        data_0211dd74.f4 = 0;
                    }
                    if ((r28 = func_0207800c(&data_0211dd74.f4)) == -1) {
                        o->err = 15;
                        func_02076684();
                        return -1;
                    }
                    r = func_0207693c(data_0211dd74.f4);
                    if (r == 4) {
                        o->err = 2;
                        func_02076684();
                        return -1;
                    }
                    if (r == 0) {
                        break;
                    }
                    if (i >= p.v[0]) {
                        o->err = 1;
                        func_02076684();
                        return -1;
                    }
                    func_02078354(wait);
                    i++;
                }
                if (r28 == -1) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                if ((data_0211dd74.fc = func_02075b44(0x58)) == 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                func_02077bd4(data_0211dd74.fc, 0, 0x58);
                for (i = 0; i < p.v[0]; i++) {
                    r = func_02078184(x74, data_0211dd74.fc);
                    if (r == -1) {
                        o->err = 15;
                        func_02076684();
                        return -1;
                    }
                    if (r == 0) if (r != 0 || *data_0211dd74.fc == 1) {
                        break;
                    }
                    func_02078354(wait);
                }
                if (i == p.v[0]) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                addr = func_0207666c(data_0211dd74.f34, data_0211dd74.f38);
                if (func_02077b28(addr, data_0211dd74.f38, addr) != 0) {
                    func_02076708(0xc);
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                data_0211dd94.f1c = 1;
                func_02076684();
                if ((data_0210d470 = func_02077c5c(2, 2, 0)) < 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                if (func_02077c58(data_0210d470, 0xffff, 1, &opt, 4) < 0) {
                    func_02076708(0xb);
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                func_02077bd4(&sa, 0, 8);
                sa.family = 2;
                sa.addr = func_02077c78(addr);
                sa.port = func_02077ca0(0x5790);
                if (func_02077c64(data_0210d470, &sa, 8) < 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
            }
            if (func_02077310(state, &x60, xb0, data_0210d470) == -1) {
                func_02076708(state + 0x1000);
                o->err = 15;
                func_02076684();
                return -1;
            }
            func_02077bd4(buf, 0, 0x5f8);
            func_02077d7c(fds);
            func_02077d88(data_0210d470, fds);
            tv.s = sec;
            tv.us = usec;
            if (func_02077bf4(data_0210d470 + 1, fds, 0, 0, &tv) > 0) {
                break;
            }
            if (++count > q[0]) {
                if (state == 0) {
                    func_02076708(0xf);
                } else if (state == 1) {
                    func_02076708(0x10);
                } else {
                    func_02076708(0x11);
                }
                ret = -1;
                goto end;
            }
            func_02078354(q[1]);
        }
        fromlen = 8;
        len = func_02077be0(data_0210d470, buf + 3, 0x5dc, 0, &from, &fromlen);
        buf[0] = data_0210d470;
        buf[1] = func_02077ce0(len);
        res = func_02076a58(state, buf, &count, xb0, data_0210d470);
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
                if (data_0210d470 != -1) {
                    func_02077c70(data_0210d470);
                }
                data_0210d470 = -1;
                if (func_02077b80() != 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                i = 0;
                func_02076a2c(4);
                tries = p.v[0];
                for (;;) {
                    if (data_0211dd74.f4 != 0) {
                        func_02075b54(data_0211dd74.f4);
                        data_0211dd74.f4 = 0;
                    }
                    if (func_0207800c(&data_0211dd74.f4) == -1) {
                        o->err = 15;
                        func_02076684();
                        return -1;
                    }
                    r = func_0207693c(data_0211dd74.f4);
                    if (r == 4) {
                        o->err = 2;
                        func_02076684();
                        return -1;
                    }
                    if (r == 0) {
                        break;
                    }
                    if (i >= tries) {
                        o->err = 1;
                        func_02076684();
                        return -1;
                    }
                    func_02078354(wait);
                    i++;
                }
                if ((data_0211dd74.fc = func_02075b44(0x58)) == 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                func_02077bd4(data_0211dd74.fc, 0, 0x58);
                n = p.v[0];
                for (i = 0; i < n; i++) {
                    r = func_02078184(x74, data_0211dd74.fc);
                    if (r == -1) {
                        o->err = 15;
                        func_02076684();
                        return -1;
                    }
                    if (r == 0) if (r != 0 || *data_0211dd74.fc == 1) {
                        break;
                    }
                    func_02078354(wait);
                }
                if (i == p.v[0]) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                if (func_02077b28(addr, data_0211dd74.f38, addr) != 0) {
                    func_02076708(0xc);
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                func_02076684();
                if ((data_0210d470 = func_02077c5c(2, 2, 0)) < 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                if (func_02077c58(data_0210d470, 0xffff, 1, &opt, 4) < 0) {
                    func_02076708(0xb);
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
                func_02077bd4(&sa, 0, 8);
                sa.family = 2;
                sa.addr = func_02077c78(addr);
                sa.port = func_02077ca0(0x5790);
                if (func_02077c64(data_0210d470, &sa, 8) < 0) {
                    o->err = 15;
                    func_02076684();
                    return -1;
                }
            }
            state = res;
            continue;
        }
        state = res;
        if (count > q[0]) {
            if (res == 0) {
                func_02076708(0xf);
            } else if (res == 1) {
                func_02076708(0x10);
            } else {
                func_02076708(0x11);
            }
            ret = -1;
            goto end;
        }
        func_02078354(q[1]);
    }
end:
    if (data_0210d470 != -1) {
        func_02077c70(data_0210d470);
    }
    data_0210d470 = -1;
    if (func_02077b80() != 0) {
        o->err = 15;
        func_02076684();
        return -1;
    }
    if (ret != 0) {
        u8 e;
        switch (func_02076714()) {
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
        func_02076684();
        return -1;
    }
    if (func_02076720(o) != 0) {
        o->err = 6;
        func_02076684();
        return -1;
    }
    return 0;
}

#pragma thumb reset
