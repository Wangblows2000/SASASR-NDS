#include <nitro/types.h>

#pragma thumb on

extern char data_0211034c[];
extern char data_02110374[];
extern s32 sSendRecvCount_gpiBuffer;
extern char data_02110398[];

s32 send(s32 sock, void *buf, s32 len, s32 flags);
s32 GOAGetLastError(s32 sock);
void gpiSetError(u8 **p, s32 code, const char *msg);
void gpiCallErrorCallback(u8 **p, s32 a, s32 b);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *gsimalloc(u32 size);
void gsifree(void *p);
void memcpy(void *dst, const void *src, u32 n);

int gpiSendData(u8 **p, s32 sock, char *buf, s32 len, s32 *closed, s32 *got, const char *tag) {
    s32 n;
    s32 e;
    char *tmp;
    n = send(sock, buf, len, 0);
    if (n == -1) {
        e = GOAGetLastError(sock);
        if (e != -6 && e != -26 && e != -76) {
            if (tag[0] == 'P' && tag[1] == 'R')
                return 3;
            gpiSetError(p, 5, data_0211034c);
            gpiCallErrorCallback(p, 3, 0);
            return 3;
        }
        *got = 0;
        *closed = 0;
    } else if (n == 0) {
        gsDebugFormat(1, 0, 0x10, data_02110374, tag);
        *got = 0;
        *closed = 1;
    } else {
        tmp = gsimalloc(n + 1);
        memcpy(tmp, buf, n);
        tmp[n] = 0;
        gsDebugFormat(1, 0, 0x20, data_02110398, sSendRecvCount_gpiBuffer++, tag, tmp);
        gsifree(tmp);
        *got = n;
        *closed = 0;
    }
    return 0;
}

#pragma thumb reset
