#include <nitro/types.h>

#pragma thumb on

extern char data_02110e5c[];
extern char data_02110e60[];
void func_020d680c(char *dst, const char *fmt, ...);
s32 func_020e378c(const char *s);
int func_020a59ac(void *p, void *c, const char *s);
int func_020a5910(void *p, void *c, const char *src, s32 n);
int func_020a590c(void *p, void *c, int a);
s32 func_0209c0c0(int a);

typedef struct {
    u8 pad[0x14];
    s32 timeout;
} Conn_020a97dc;

int func_020a97dc(void *p, Conn_020a97dc *c, const char *data, s32 len) {
    char buf[0x20];
    int r;
    if (c == 0)
        return 3;
    if (data == 0)
        data = data_02110e5c;
    if (len == -1)
        len = func_020e378c(data);
    func_020d680c(buf, data_02110e60, len);
    r = func_020a59ac(p, c, buf);
    if (r != 0)
        return r;
    r = func_020a5910(p, c, data, len);
    if (r != 0)
        return r;
    r = func_020a590c(p, c, 0);
    if (r != 0)
        return r;
    c->timeout = func_0209c0c0(0) + 10000;
    return 0;
}

#pragma thumb reset
