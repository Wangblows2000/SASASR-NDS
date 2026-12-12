#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    s32 sock;
    s32 cap;
} Conn_020ac2bc;

typedef struct {
    u8 pad0[8];
    s32 len;
    u8 padC[0x18 - 0xc];
    s32 cap;
    u8 pad1c[0x28 - 0x1c];
    char *buf;
    s32 state;
} State_020ac2bc;

extern Conn_020ac2bc data_021115a0;
extern State_020ac2bc data_02121050;

BOOL func_020ac450(s32 sock);
void *func_0209c68c(void *p, u32 size);
s32 func_0209bd94(s32 sock, void *buf, s32 len, s32 flags);
void func_020ac260(void);
s32 func_020ac77c(char *p, s32 len);
void func_020e12ac(void *dst, const void *src, u32 n);

BOOL func_020ac2bc(void) {
    s32 n;
    s32 k;
    s32 sock;
    s32 cap;
    Conn_020ac2bc *c = &data_021115a0;
    sock = c->sock;
    if (sock == -1)
        return FALSE;
    if (data_02121050.state != 5)
        return FALSE;
    if (func_020ac450(sock)) {
        do {
            if (data_02121050.cap - data_02121050.len < 0x80) {
                if (data_02121050.cap < 0x100)
                    data_02121050.cap = cap = 0x100;
                else
                    cap = data_02121050.cap = data_02121050.cap * 2;
                data_02121050.buf = func_0209c68c(data_02121050.buf, cap + 1);
                if (data_02121050.buf == 0)
                    return FALSE;
            }
            n = func_0209bd94(c->sock, data_02121050.buf + data_02121050.len,
                              data_02121050.cap - data_02121050.len, 0);
            if (n <= 0) {
                func_020ac260();
                return FALSE;
            }
            data_02121050.len += n;
            data_02121050.buf[data_02121050.len] = 0;
            k = func_020ac77c(data_02121050.buf, data_02121050.len);
            if (k == data_02121050.len) {
                data_02121050.len = 0;
            } else {
                func_020e12ac(data_02121050.buf, data_02121050.buf + k, data_02121050.len - k);
                data_02121050.len -= k;
            }
        } while (func_020ac450(c->sock));
    }
    if (data_021115a0.sock == -1)
        return FALSE;
    return TRUE;
}

#pragma thumb reset
