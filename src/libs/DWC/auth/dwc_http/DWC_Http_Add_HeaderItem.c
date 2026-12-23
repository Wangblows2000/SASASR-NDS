#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

extern char data_0210c434[];
extern char data_0210c38c[];
s32 strlen(const char *s);
char *strstr(const char *s, const char *sub);
BOOL DWCi_Http_GrowBuffer(u8 *o, W24Buf *b, s32 n);
void *memmove(void *dst, const void *src, u32 n);
s32 OS_SNPrintf(char *buf, u32 n, const char *fmt, ...);

BOOL DWC_Http_Add_HeaderItem(u8 *o, const char *key, const char *val) {
    s32 n;
    char *p;
    char c;
    W24Buf *b = (W24Buf *)(o + 0x1a34);
    n = strlen(val) + (strlen(data_0210c434) - 4 + strlen(key));
    if (n + 1 > b->end - b->cur) {
        if (!DWCi_Http_GrowBuffer(o, b, n - (b->end - b->cur) + 1)) {
            return TRUE;
        }
    }
    p = strstr(b->base, data_0210c38c) + 2;
    c = *p;
    memmove(p + n, p, strlen(p) + 1);
    p[OS_SNPrintf(p, n + 1, data_0210c434, key, val)] = c;
    b->cur += n;
    return FALSE;
}

#pragma thumb reset
