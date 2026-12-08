#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[8];
} SockAddr_020b09f4;

typedef struct {
    s32 sock;
    u8 pad[0xc0];
    u32 fc4;
} UnkStruct_020b09f4;

extern char data_02121a68[];
extern char data_021129bc[];
extern char data_021129e0[];
extern char data_02112a20[];
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_0209c620(s32 type, s32 cat, s32 level, const void *buf, s32 len);
BOOL func_0209bfb0(s32 sock);
s32 func_0209bda4(s32 sock, void *buf, s32 len, s32 flags, void *from, s32 *fromlen);
void func_020b1890(UnkStruct_020b09f4 *c, void *buf, s32 len, void *from);

void func_020b09f4(UnkStruct_020b09f4 *c) {
    SockAddr_020b09f4 from;
    s32 fromlen;
    s32 n;
    fromlen = 8;
    if (c->fc4 == 0 || !func_0209bfb0(c->sock)) {
        return;
    }
    do {
        n = func_0209bda4(c->sock, data_02121a68, 0xff, 0, &from, &fromlen);
        if (n != -1) {
            data_02121a68[n] = 0;
            func_0209c578(3, 0, 0x10, data_021129bc, n);
            func_0209c620(3, 0, 0x20, data_02121a68, n);
            func_020b1890(c, data_02121a68, n, &from);
        } else if (n == 0) {
            func_0209c578(3, 0, 0x10, data_021129e0, n);
        } else {
            func_0209c578(3, 0, 0x10, data_02112a20, n);
        }
    } while (func_0209bfb0(c->sock));
}

#pragma thumb reset
