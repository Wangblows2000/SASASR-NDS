// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void *RakuRaku_ParsePacket(void *ctx, int *tag, u32 *len);
void RakuRaku_AesKeyUnwrap(void *dst, void *src, u32 len, void *key, int n);
void memcpy(void *dst, const void *src, u32 n);

u32 RakuRaku_DecodePacket(void *ctx, int want, void *dst, void *key) {
    int tag;
    u32 len;
    void *src = RakuRaku_ParsePacket(ctx, &tag, &len);
    if (src == NULL) {
        return 0;
    }
    if (tag != want) {
        return 0;
    }
    if (key != NULL) {
        RakuRaku_AesKeyUnwrap(dst, src, len, key, 0x10);
        len -= 8;
    } else {
        memcpy(dst, src, len);
    }
    return len;
}

#pragma thumb reset
