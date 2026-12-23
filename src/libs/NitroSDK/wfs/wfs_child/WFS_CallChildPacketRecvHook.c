#include <nitro/types.h>

typedef struct {
    const u8 *buf;  /* 0x0 */
    u32 len;        /* 0x4 */
    u32 mask;       /* 0x8 */
} UnkArg_020dda38;

u32 MATH_CountLeadingZerosFunc(u32 x);
void WBT_CallPacketRecvHook(void *ctx, u32 aid, const u8 *buf, u32 len);

#pragma thumb on

void WFS_CallChildPacketRecvHook(u8 *p, UnkArg_020dda38 *a) {
    u32 m = a->mask;
    u32 n = 32 - MATH_CountLeadingZerosFunc(~m & (m - 1));
    WBT_CallPacketRecvHook(p + 0x10, n, a->buf, a->len);
}

#pragma thumb reset
