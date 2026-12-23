#include <nitro/types.h>

#pragma thumb on

void RakuRaku_NextRecord(u8 **cur, u8 *end, void *a, void *b);

void RakuRaku_GetFirstRecord(u16 *p, void *a, void *b) {
    u8 *cur = (u8 *)p + 8;
    u16 v = *p;
    RakuRaku_NextRecord(&cur, cur + (u16)((u8)(v >> 8) | (0xff00 & (v << 8))), a, b);
}

#pragma thumb reset
