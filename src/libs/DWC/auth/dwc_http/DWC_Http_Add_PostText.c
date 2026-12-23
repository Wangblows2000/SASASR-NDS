#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

extern char data_0210c44c[];
s32 strlen(const char *s);
BOOL DWCi_Http_GrowBuffer(u8 *o, W24Buf *b, s32 n);
s32 OS_SNPrintf(char *buf, u32 n, const char *fmt, ...);

BOOL DWC_Http_Add_PostText(u8 *o, const char *s) {
    s32 n;
    s32 avail;
    s32 r;
    W24Buf *b = (W24Buf *)(o + 0x1a34);
    n = strlen(s);
    avail = b->end - b->cur;
    if (n > avail) {
        if (!DWCi_Http_GrowBuffer(o, b, n - avail + 1)) {
            return TRUE;
        }
        avail = b->end - b->cur;
    }
    r = OS_SNPrintf(b->cur, avail, data_0210c44c, s);
    if (r != n) {
        return TRUE;
    }
    b->cur += r;
    return FALSE;
}

#pragma thumb reset
