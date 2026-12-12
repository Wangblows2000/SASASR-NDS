// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 len;      /* 0x00 */
    u16 f2;       /* 0x02 */
    u8 data[4];   /* 0x04 */
} W60Body_02076d50;

typedef struct {
    u8 pad0[6];
    u16 f6;       /* 0x06 */
    u8 pad8[2];
    u16 fa;       /* 0x0a */
    u16 fc;       /* 0x0c */
    u8 fe;        /* 0x0e */
    u8 padf;
    u8 f10[8];    /* 0x10 */
    W60Body_02076d50 body;  /* 0x18 */
} W60Msg_02076d50;

extern char data_0210d4dc[];
extern u8 data_0211ead4[];
void func_02077bc4(void *dst, const void *src, u32 n);
u32 func_02077cf8(const char *s);
s32 func_020779fc(u8 *key, u32 n, const char *s, u32 len);
void func_02076708(s32 err);
u32 func_02077ce0(u16 v);
s32 func_02076e44(u32 v, u8 *key);
void *func_02075b44(u32 size);
s32 func_0207780c(u8 *src, void *dst, u32 n, u8 k, u16 *p, u8 *q, u32 m);
void func_02075b54(void *p);
s32 func_02076714(void);
u16 func_02077ca0(u16 v);

s32 func_02076d50(W60Msg_02076d50 *o) {
    W60Body_02076d50 *b;
    u8 key[8];
    u32 n;
    void *buf;
    s32 r;

    b = &o->body;
    func_02077bc4(key, o->f10, 8);
    if (func_020779fc(key, 8, data_0210d4dc, func_02077cf8(data_0210d4dc)) == -1) {
        func_02076708(2);
        return -100;
    }
    r = func_02076e44(func_02077ce0(o->f6), key);
    if (r != 0) {
        return r;
    }
    if (func_02077ce0(o->f6) == 0x1000) {
        func_02077bc4(data_0211ead4, key, 8);
    }
    if (!(func_02077ce0(o->fc) & 0xf)) {
        return 0;
    }
    n = func_02077ce0(b->len);
    buf = func_02075b44(n);
    if (buf == NULL) {
        func_02076708(2);
        return 100;
    }
    if (func_0207780c(b->data, buf, n, o->fe, &b->f2, data_0211ead4, 8) < 0) {
        func_02075b54(buf);
        if (func_02076714() == 2) {
            return 100;
        }
        return 200;
    }
    func_02077bc4(b, buf, n);
    o->fa = func_02077ca0(n);
    func_02075b54(buf);
    return 0;
}

#pragma thumb reset
