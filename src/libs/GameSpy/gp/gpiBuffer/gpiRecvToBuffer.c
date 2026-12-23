#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *data;
    s32 cap;
    s32 len;
} Buf_020a59c8;

extern char data_02110338[];
extern char data_021103ac[];
extern char data_021103d8[];
extern s32 sSendRecvCount_gpiBuffer[2];
extern char data_021103fc[];
extern char data_02110410[];

s32 recv(s32 sock, void *buf, s32 len, s32 flags);
s32 GOAGetLastError(s32 sock);
void gpiSetErrorString(void *p, const char *msg);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *gsimalloc(u32 size);
void *gsirealloc(void *p, u32 size);
void gsifree(void *p);
void memcpy(void *dst, const void *src, u32 n);

int gpiRecvToBuffer(u8 **p, s32 sock, Buf_020a59c8 *b, s32 *outTotal, s32 *outClosed, const char *tag) {
    char *data;
    s32 cap;
    s32 len;
    s32 total;
    s32 closed;
    s32 n;
    s32 e;
    char *tmp;
    data = b->data;
    len = b->len;
    cap = b->cap;
    total = 0;
    closed = 0;
    do {
        if (len + 0x800 > cap) {
            cap = len + 0x800;
            data = gsirealloc(data, cap + 1);
            if (data == 0) {
                gpiSetErrorString(p, data_02110338);
                return 1;
            }
            b->cap = cap;
            b->data = data;
        }
        n = recv(sock, data + len, cap - len, 0);
        if (n == -1) {
            e = GOAGetLastError(sock);
            if (e != -6 && e != -26 && e != -76) {
                gpiSetErrorString(p, data_021103ac);
                return 3;
            }
        } else if (n == 0) {
            closed = 1;
            gsDebugFormat(1, 0, 0x10, data_021103d8, tag);
        } else {
            tmp = gsimalloc(n + 1);
            memcpy(tmp, data + len, n);
            tmp[n] = 0;
            gsDebugFormat(1, 0, 0x20, data_021103fc, sSendRecvCount_gpiBuffer[1]++, tag, tmp);
            gsifree(tmp);
            len += n;
            total += n;
        }
        data[len] = 0;
    } while (n >= 0 && closed == 0 && total < 0x20000);
    if (total != 0)
        gsDebugFormat(1, 0, 0x20, data_02110410, tag, total);
    b->data = data;
    b->len = len;
    b->cap = cap;
    *outTotal = total;
    *outClosed = closed;
    return 0;
}

#pragma thumb reset
