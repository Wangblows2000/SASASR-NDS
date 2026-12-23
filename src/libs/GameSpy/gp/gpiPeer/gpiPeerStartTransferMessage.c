#include <nitro/types.h>

#pragma thumb on

extern char data_02110e48[];
void OS_SPrintf(char *dst, const char *fmt, ...);
int gpiSendOrBufferString(void *p, void *c, const char *s);

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Ver_020a97a0;

int gpiPeerStartTransferMessage(void *p, void *c, int a2, Ver_020a97a0 *v) {
    char buf[0x40];
    u32 b = v->b;
    u32 a = v->a;
    u32 cc = v->c;
    if (v == 0)
        return 3;
    OS_SPrintf(buf, data_02110e48, a2, a, b, cc);
    return gpiSendOrBufferString(p, c, buf);
}

#pragma thumb reset
