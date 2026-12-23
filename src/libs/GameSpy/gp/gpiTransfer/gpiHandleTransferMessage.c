#include <nitro/types.h>

#pragma thumb on

extern char data_0211148c[];
extern char data_02111494[];

BOOL gpiValueForKey(const char *src, const char *key, char *dst, int n);
int STD_TSScanf(const char *s, const char *fmt, ...);
int gpiSendTransferReply(void *p, void *v, void *c, s32 n, const char *data);

void gpiHandleTransferMessage(void *p, void *c, u32 unused, const char *src) {
    char buf[0x40];
    s32 z;
    s32 y;
    s32 x;
    if (gpiValueForKey(src, data_0211148c, buf, 0x40)) {
        if (STD_TSScanf(buf, data_02111494, &x, &y, &z) == 3) {
            gpiSendTransferReply(p, &x, c, 2, 0);
        }
    }
}

#pragma thumb reset
