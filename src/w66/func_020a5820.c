#include <nitro/types.h>

#pragma thumb on

extern char data_0211034c[];
extern char data_02110374[];
extern s32 data_02121038;
extern char data_02110398[];

s32 func_0209bdc8(s32 sock, void *buf, s32 len, s32 flags);
s32 func_0209be4c(s32 sock);
void func_020abe6c(u8 **p, s32 code, const char *msg);
void func_020a5dac(u8 **p, s32 a, s32 b);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *func_0209c67c(u32 size);
void func_0209c69c(void *p);
void func_020e1294(void *dst, const void *src, u32 n);

int func_020a5820(u8 **p, s32 sock, char *buf, s32 len, s32 *closed, s32 *got, const char *tag) {
    s32 n;
    s32 e;
    char *tmp;
    n = func_0209bdc8(sock, buf, len, 0);
    if (n == -1) {
        e = func_0209be4c(sock);
        if (e != -6 && e != -26 && e != -76) {
            if (tag[0] == 'P' && tag[1] == 'R')
                return 3;
            func_020abe6c(p, 5, data_0211034c);
            func_020a5dac(p, 3, 0);
            return 3;
        }
        *got = 0;
        *closed = 0;
    } else if (n == 0) {
        func_0209c578(1, 0, 0x10, data_02110374, tag);
        *got = 0;
        *closed = 1;
    } else {
        tmp = func_0209c67c(n + 1);
        func_020e1294(tmp, buf, n);
        tmp[n] = 0;
        func_0209c578(1, 0, 0x20, data_02110398, data_02121038++, tag, tmp);
        func_0209c69c(tmp);
        *got = n;
        *closed = 0;
    }
    return 0;
}

#pragma thumb reset
