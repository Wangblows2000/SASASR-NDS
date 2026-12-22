#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x455];
    u8 state;
} UnkSsl_020beaac;

typedef struct {
    u8 pad0[0xc];
    UnkSsl_020beaac *ssl;
} UnkConn_020beaac;

extern void *(*data_02121dec)(u32 size);
extern void (*data_02121e1c)(void *p);

void func_020d5208(const void *src, void *dst, u32 len);
s32 func_020bdd04(UnkSsl_020beaac *s, u8 *buf);
u32 func_020bb8b0(u8 *d1, u32 l1, u8 *d2, u32 l2, UnkConn_020beaac *c);

s32 func_020beaac(const u8 *src1, u32 len1, const u8 *src2, u32 len2, UnkConn_020beaac *c) {
    s32 chunk;
    u32 total;
    UnkSsl_020beaac *ssl = c->ssl;
    u32 n2;
    s32 left = len1 + len2;
    u8 *rec;
    s32 sent = 0;
    u32 n1;
    do {
        chunk = left > 0xb4f ? 0xb4f : left;
        rec = (u8 *)data_02121dec(chunk + 0x19);
        if (rec == 0) {
            break;
        }
        n1 = chunk;
        if (len1 < chunk) {
            n1 = len1;
        }
        n2 = chunk - n1;
        func_020d5208(src1, rec + 5, n1);
        src1 += n1;
        len1 -= n1;
        func_020d5208(src2, rec + 5 + n1, n2);
        src2 += n2;
        rec[0] = 0x17;
        rec[1] = 3;
        rec[2] = 0;
        rec[3] = chunk >> 8;
        rec[4] = chunk;
        total = func_020bdd04(ssl, rec);
        if (func_020bb8b0(rec, total, 0, 0, c) < total) {
            chunk = 0;
        }
        data_02121e1c(rec);
        left -= chunk; sent += chunk;
    } while (left != 0 && chunk != 0);
    return sent;
}

#pragma thumb reset
