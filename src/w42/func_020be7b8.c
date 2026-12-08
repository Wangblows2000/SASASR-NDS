#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
} UnkSsl_020be7b8;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020be7b8 *ssl;
    u8 pad10[0x8];
    u16 f18;
    u8 pad1a[2];
    void *f1c;
} UnkConn_020be7b8;

void func_020be4ac(UnkConn_020be7b8 *c);
s32 func_020be1c4(UnkConn_020be7b8 *c);
void func_020bd7e4(UnkSsl_020be7b8 *s);
s32 func_020be794(UnkConn_020be7b8 *c);
void func_020be3c0(UnkConn_020be7b8 *c);
void func_020be5c4(UnkConn_020be7b8 *c);
void func_020bd7a4(UnkSsl_020be7b8 *s);
void func_020bc94c(UnkSsl_020be7b8 *s, void *p, u16 n);

#pragma thumb on
s32 func_020be7b8(UnkConn_020be7b8 *c) {
    UnkSsl_020be7b8 *s = c->ssl;
    s32 r;
    func_020be4ac(c);
    for (;;) {
        r = func_020be1c4(c);
        if (r == 9)
            return 1;
        if (r == 4 || s->f31 != 0)
            break;
    }
    if (s->f31 != 0) {
        func_020bd7e4(s);
        if (func_020be794(c) != 0)
            return 1;
        func_020be3c0(c);
    } else {
        func_020be5c4(c);
        func_020bd7a4(s);
        if (s->f30 != 0)
            func_020bc94c(s, c->f1c, c->f18);
        func_020bd7e4(s);
        func_020be3c0(c);
        if (func_020be794(c) != 0)
            return 1;
    }
    ((u8 *)s)[0x455] = 8;
    return 0;
}
#pragma thumb reset
