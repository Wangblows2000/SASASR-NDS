#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

typedef struct {
    UnkStr20_0208e52c key;
    u8 data[0x20];
} UnkMsg_0208e634;

extern UnkHex_0208e52c data_020fdf08;
extern UnkStr20_0208e52c data_0210ea14;
extern char data_0210ea84[];
extern char data_0210ea58[];
extern char data_0210ea8c[];

void func_0208e944(void);
void func_02075984(void *p);
void func_020e1294(void *dst, const void *src, u32 n);
void func_020d09a4(u8 *out, void *data, u32 len);
u32 func_020e378c(const char *s);
void func_020e3818(char *dst, const char *src, u32 n);
s32 func_020e392c(const void *a, const void *b, u32 n);
BOOL func_0208e52c(u8 *buf, s32 len);

void func_0208e634(u8 *buf, s32 len, s32 err) {
    data_0210e9e4.unk8 = -1;
    if (data_0210e9e4.state == 1) {
        return;
    }
    if (err == 0) {
    switch (data_0210e9e4.state) {
    case 5:
        if (len == 0x20) {
            UnkMsg_0208e634 msg;
            u8 *d = (u8 *)data_0210e9e4.unk58 + 0x14;
            UnkHex_0208e52c hex = data_020fdf08;
            s32 i;
            {
                u8 *dst = (u8 *)&msg.key;
                const u8 *src = (const u8 *)&data_0210ea14;
                u32 k = 20; do { *dst++ = *src++; } while (--k);
            }
            func_020e1294(msg.data, buf, 0x20);
            func_020d09a4(d, &msg, 0x34);
            for (i = 0; i < 20; i++) {
                data_0210e9e4.unk58[i * 2] = hex.s[d[i] >> 4];
                data_0210e9e4.unk58[i * 2 + 1] = hex.s[d[i] & 0xf];
            }
            *(data_0210e9e4.unk58 - func_020e378c(data_0210ea84)) = '&';
            func_020e3818(data_0210ea58, data_0210e9e4.unk58, 0x29);
            data_0210e9e4.state = 6;
        } else {
            func_0208e944();
        }
        func_02075984(buf);
        return;
    case 7:
        if (func_020e392c(buf, data_0210ea8c, func_020e378c(data_0210ea8c)) == 0) {
            func_02075984(buf);
            func_0208e944();
            return;
        }
        if (data_0210e9e4.unk60) {
            func_02075984(data_0210e9e4.unk60);
            data_0210e9e4.unk60 = 0;
        }
        if (!func_0208e52c(buf, len)) {
            func_02075984(buf);
            func_0208e944();
            return;
        }
        if (data_0210e9e4.unk70 && !data_0210e9e4.unk70(buf, len)) {
            func_02075984(buf);
            func_0208e944();
            return;
        }
        data_0210e9e4.unk60 = buf;
        data_0210e9e4.unk64 = len;
        data_0210e9e4.state = 8;
        return;
    }
    } else {
        func_0208e944();
    }
}

#pragma thumb reset
