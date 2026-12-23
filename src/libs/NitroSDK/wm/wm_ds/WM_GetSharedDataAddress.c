#include <nitro/types.h>

typedef struct {
    u16 bitmap;
    u16 done;
    u8 data[0x1fc];
} UnkBuf_020dfbb0;

void *WmGetSharedDataAddress(void *c, u16 bits, void *data, u32 aid);

#pragma thumb on
void *WM_GetSharedDataAddress(void *c, UnkBuf_020dfbb0 *b, u32 aid) {
    u32 bit = 1 << aid;
    u16 bits;
    u16 done;

    if (c == NULL) {
        return NULL;
    }
    if (b == NULL) {
        return NULL;
    }
    bits = b->bitmap;
    done = b->done;
    if (!(bits & bit)) {
        return NULL;
    }
    if (done & bit) {
        return WmGetSharedDataAddress(c, bits, b->data, aid);
    }
    return NULL;
}
#pragma thumb reset
