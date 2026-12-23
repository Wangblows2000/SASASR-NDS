#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

extern char data_0210c440[];
extern char data_0210c444[];
s32 strlen(const char *s);
s32 DWC_Base64Encode(u64 v, char *out, s32 n);
BOOL DWCi_Http_GrowBuffer(u8 *o, W24Buf *b, s32 n);
s32 OS_SNPrintf(char *buf, u32 n, const char *fmt, ...);

BOOL DWC_Http_Add_PostBase64Item(u8 *o, const char *name, u64 v) {
    s32 vl;
    s32 n;
    s32 avail;
    char *p;
    W24Buf *b = (W24Buf *)(o + 0x1a34);
    const char *fmt = data_0210c440;
    if (*(u32 *)(o + 0x1a30) != 0) {
        fmt = data_0210c444;
    }
    (*(u32 *)(o + 0x1a30))++;
    vl = DWC_Base64Encode(v, NULL, 0);
    n = vl + (strlen(fmt) - 2 + strlen(name));
    avail = b->end - b->cur;
    if (n > avail) {
        if (!DWCi_Http_GrowBuffer(o, b, n - avail + 1)) {
            return TRUE;
        }
        avail = b->end - b->cur;
    }
    b->cur += OS_SNPrintf(b->cur, avail, fmt, name);
    if (DWC_Base64Encode(v, b->cur, b->end - b->cur - 1) < 0) {
        return TRUE;
    }
    p = b->cur;
    b->cur = p + vl;
    p[vl] = 0;
    return FALSE;
}

#pragma thumb reset
