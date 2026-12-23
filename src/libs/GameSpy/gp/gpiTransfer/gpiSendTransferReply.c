#include <nitro/types.h>

#pragma thumb on

extern char data_02111470[];
extern char data_02111474[];

int gpiPeerStartTransferMessage(void *p, void *c, int a2, void *v);
void OS_SPrintf(char *dst, const char *fmt, ...);
int gpiSendOrBufferString(void *p, void *c, const char *s);
int gpiPeerFinishTransferMessage(void *p, void *c, const char *data, s32 len);

int gpiSendTransferReply(void *p, void *v, void *c, s32 n, const char *data) {
    char buf[0x20];
    int ret;
    if (data == 0) {
        data = data_02111470;
    }
    ret = gpiPeerStartTransferMessage(p, c, 0xc9, v);
    if (ret != 0) {
        return ret;
    }
    OS_SPrintf(buf, data_02111474, 1, n);
    ret = gpiSendOrBufferString(p, c, buf);
    if (ret != 0) {
        return ret;
    }
    ret = gpiPeerFinishTransferMessage(p, c, data, -1);
    if (ret != 0) {
        return ret;
    }
    return 0;
}

#pragma thumb reset
