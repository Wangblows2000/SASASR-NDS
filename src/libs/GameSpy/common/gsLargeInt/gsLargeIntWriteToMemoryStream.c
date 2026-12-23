#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 len;
    u32 d[64];
} UnkBn_0209d8ac;

void *memcpy(void *dst, const void *src, u32 n);
BOOL gsLargeIntReverseBytes(UnkBn_0209d8ac *b);

BOOL gsLargeIntWriteToMemoryStream(const UnkBn_0209d8ac *b, u8 *out) {
    UnkBn_0209d8ac tmp;
    memcpy(&tmp, b, sizeof(tmp));
    gsLargeIntReverseBytes(&tmp);
    memcpy(out, tmp.d, tmp.len * 4);
    return TRUE;
}

#pragma thumb reset
