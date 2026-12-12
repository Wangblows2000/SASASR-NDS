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
extern s32 data_02121038[2];
extern char data_021103fc[];
extern char data_02110410[];

s32 func_0209bd94(s32 sock, void *buf, s32 len, s32 flags);
s32 func_0209be4c(s32 sock);
void func_020abe88(void *p, const char *msg);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *func_0209c67c(u32 size);
void *func_0209c68c(void *p, u32 size);
void func_0209c69c(void *p);
void func_020e1294(void *dst, const void *src, u32 n);

int func_020a59c8(u8 **p, s32 sock, Buf_020a59c8 *b, s32 *outTotal, s32 *outClosed, const char *tag) {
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
            data = func_0209c68c(data, cap + 1);
            if (data == 0) {
                func_020abe88(p, data_02110338);
                return 1;
            }
            b->cap = cap;
            b->data = data;
        }
        n = func_0209bd94(sock, data + len, cap - len, 0);
        if (n == -1) {
            e = func_0209be4c(sock);
            if (e != -6 && e != -26 && e != -76) {
                func_020abe88(p, data_021103ac);
                return 3;
            }
        } else if (n == 0) {
            closed = 1;
            func_0209c578(1, 0, 0x10, data_021103d8, tag);
        } else {
            tmp = func_0209c67c(n + 1);
            func_020e1294(tmp, data + len, n);
            tmp[n] = 0;
            func_0209c578(1, 0, 0x20, data_021103fc, data_02121038[1]++, tag, tmp);
            func_0209c69c(tmp);
            len += n;
            total += n;
        }
        data[len] = 0;
    } while (n >= 0 && closed == 0 && total < 0x20000);
    if (total != 0)
        func_0209c578(1, 0, 0x20, data_02110410, tag, total);
    b->data = data;
    b->len = len;
    b->cap = cap;
    *outTotal = total;
    *outClosed = closed;
    return 0;
}

#pragma thumb reset
