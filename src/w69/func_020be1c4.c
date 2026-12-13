#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x454];
    u8 server;  /* 0x454 */
    u8 state;   /* 0x455 */
} UnkStruct_020be1c4_Ssl;

typedef struct {
    u8 pad0[8];
    u8 type;                     /* 0x08 */
    u8 pad9[3];
    UnkStruct_020be1c4_Ssl *ssl; /* 0x0c */
} UnkStruct_020be1c4;

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
u8 *func_020bb670(u32 *out, UnkStruct_020be1c4 *c);
void func_020bb70c(u32 n, UnkStruct_020be1c4 *c);
s32 func_020bdec4(u8 *dst, u32 len, UnkStruct_020be1c4 *c);
void func_020bd4d0(UnkStruct_020be1c4_Ssl *ssl, u8 *p);
void func_020bdf08(UnkStruct_020be1c4_Ssl *ssl, u8 *buf, u32 len);
void func_020bdf28(UnkStruct_020be1c4_Ssl *ssl, u8 *buf);

u8 func_020be1c4(UnkStruct_020be1c4 *c) {
    UnkStruct_020be1c4_Ssl *ssl = c->ssl;
    u32 n;
    u8 *p;
    u8 *buf;
    do {
        p = func_020bb670(&n, c);
        if (n >= 5) goto have;
    } while (n != 0 && c->type != 0);
    { ssl->state = 9; return 9; }
have:
    if (p[0] == 0x80) {
        if (ssl->server != 0 && ssl->state == 0) {
            n = p[1];
            func_020bb70c(2, c);
            buf = data_02121dec(n);
            if (buf == 0) { ssl->state = 9; return 9; }
            if (func_020bdec4(buf, n, c) == 0 && buf[0] == 1) {
                func_020bd4d0(ssl, buf + 1);
            } else {
                ssl->state = 9;
            }
            func_020bdf08(ssl, buf, n);
            data_02121e1c(buf);
        } else {
            ssl->state = 9;
        }
    } else {
        n = (p[3] << 8) + p[4] + 5;
        if (n > 0x4805) { ssl->state = 9; return 9; }
        buf = data_02121dec(n);
        if (buf == 0) { ssl->state = 9; return 9; }
        if (func_020bdec4(buf, n, c) != 0) {
            data_02121e1c(buf);
            ssl->state = 9;
            return 9;
        }
        func_020bdf28(ssl, buf);
    }
    return ssl->state;
}

#pragma thumb reset
