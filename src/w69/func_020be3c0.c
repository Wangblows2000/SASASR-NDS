#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1cc];
    u8 seq[8];                  /* 0x1cc */
    u8 pad1d4[0x2ec - 0x1d4];
    u8 shabak[0x5c];            /* 0x2ec */
    u8 sha[0x5c];               /* 0x348 */
    u8 md5bak[0x58];            /* 0x3a4 */
    u8 md5[0x58];               /* 0x3fc */
    u8 server;                  /* 0x454 */
    u8 state;                   /* 0x455 */
} UnkStruct_020be3c0_Ssl;

typedef struct {
    u8 pad0[0xc];
    UnkStruct_020be3c0_Ssl *ssl; /* 0x0c */
} UnkStruct_020be3c0;

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);
void func_020d5174(void *dst, u32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020bd98c(UnkStruct_020be3c0_Ssl *ssl, u8 *out, u8 flag);
void func_020bda1c(UnkStruct_020be3c0_Ssl *ssl, u8 *out, u8 flag);
void func_020bdf08(UnkStruct_020be3c0_Ssl *ssl, u8 *buf, u32 len);
s32 func_020bdd04(UnkStruct_020be3c0_Ssl *ssl, u8 *buf);
u32 func_020bb8b0(u8 *d1, u32 l1, u8 *d2, u32 l2, UnkStruct_020be3c0 *c);

void func_020be3c0(UnkStruct_020be3c0 *c) {
    UnkStruct_020be3c0_Ssl *ssl = c->ssl;
    u8 *buf = data_02121dec(0x83);
    if (buf == 0) {
        ssl->state = 9;
        return;
    }
    buf[0] = 0x14;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = 0;
    buf[4] = 1;
    buf[5] = 1;
    func_020d5174(ssl->seq, 0, 8);
    buf[6] = 0x16;
    buf[7] = 3;
    buf[8] = 0;
    buf[9] = 0;
    buf[10] = 0x28;
    buf[11] = 0x14;
    buf[12] = 0;
    buf[13] = 0;
    buf[14] = 0x24;
    func_020d5208(ssl->md5bak, ssl->md5, 0x58);
    func_020bd98c(ssl, buf + 0xf, 0);
    func_020d5208(ssl->md5, ssl->md5bak, 0x58);
    func_020d5208(ssl->shabak, ssl->sha, 0x5c);
    func_020bda1c(ssl, buf + 0x1f, 0);
    func_020d5208(ssl->sha, ssl->shabak, 0x5c);
    func_020bdf08(ssl, buf + 0xb, 0x28);
    func_020bb8b0(buf, func_020bdd04(ssl, buf + 6) + 6, 0, 0, c);
    data_02121e1c(buf);
}

#pragma thumb reset
