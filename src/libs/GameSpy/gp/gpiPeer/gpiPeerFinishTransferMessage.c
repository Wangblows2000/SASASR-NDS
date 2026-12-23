#include <nitro/types.h>

#pragma thumb on

extern char data_02110e5c[];
extern char data_02110e60[];
void OS_SPrintf(char *dst, const char *fmt, ...);
s32 strlen(const char *s);
int gpiSendOrBufferString(void *p, void *c, const char *s);
int gpiSendOrBufferStringLenToPeer(void *p, void *c, const char *src, s32 n);
int func_020a590c(void *p, void *c, int a);
s32 gsiTimeInSec(int a);

typedef struct {
    u8 pad[0x14];
    s32 timeout;
} Conn_020a97dc;

int gpiPeerFinishTransferMessage(void *p, Conn_020a97dc *c, const char *data, s32 len) {
    char buf[0x20];
    int r;
    if (c == 0)
        return 3;
    if (data == 0)
        data = data_02110e5c;
    if (len == -1)
        len = strlen(data);
    OS_SPrintf(buf, data_02110e60, len);
    r = gpiSendOrBufferString(p, c, buf);
    if (r != 0)
        return r;
    r = gpiSendOrBufferStringLenToPeer(p, c, data, len);
    if (r != 0)
        return r;
    r = func_020a590c(p, c, 0);
    if (r != 0)
        return r;
    c->timeout = gsiTimeInSec(0) + 10000;
    return 0;
}

#pragma thumb reset
