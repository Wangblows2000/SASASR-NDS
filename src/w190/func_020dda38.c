#include <nitro/types.h>

typedef struct {
    const u8 *buf;  /* 0x0 */
    u32 len;        /* 0x4 */
    u32 mask;       /* 0x8 */
} UnkArg_020dda38;

u32 func_020d022c(u32 x);
void func_020dc4f4(void *ctx, u32 aid, const u8 *buf, u32 len);

#pragma thumb on

void func_020dda38(u8 *p, UnkArg_020dda38 *a) {
    u32 m = a->mask;
    u32 n = 32 - func_020d022c(~m & (m - 1));
    func_020dc4f4(p + 0x10, n, a->buf, a->len);
}

#pragma thumb reset
