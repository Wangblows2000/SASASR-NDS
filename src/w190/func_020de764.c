#include <nitro/types.h>

typedef struct UnkSub_020de764 {
    u8 pad00[0xc];
    u32 fc;         /* 0x00c */
    u8 pad10[0x3e - 0x10];
    u16 f3e;        /* 0x03e */
    u8 pad40[0xf8 - 0x40];
    u16 ff8;        /* 0x0f8 */
    u8 padfa[0x188 - 0xfa];
    u16 f188;       /* 0x188 */
} UnkSub_020de764;

typedef struct UnkWork_020de764 {
    u32 f0;
    UnkSub_020de764 *sub;   /* 0x4 */
} UnkWork_020de764;

UnkWork_020de764 *func_020de228(void);
s32 func_020de274(u32 n, ...);
void func_020d74f4(void *p, u32 size);

#pragma thumb on

u32 func_020de764(void) {
    u32 n;
    BOOL single;
    UnkWork_020de764 *w = func_020de228();
    if (func_020de274(2, 7, 8) != 0) {
        return 0;
    }
    func_020d74f4(&w->sub->fc, 4);
    if (w->sub->fc == 1) {
        return 0;
    }
    func_020d74f4(&w->sub->f188, 2);
    single = TRUE;
    if (w->sub->f188 != 0) {
        single = FALSE;
    }
    func_020d74f4(&w->sub->f3e, 2);
    n = w->sub->f3e;
    if (single == TRUE) {
        func_020d74f4(&w->sub->ff8, 2);
        return (((n + 12) * w->sub->ff8 + 0x29) & ~0x1f) << 1;
    }
    return ((n + 0x51) & ~0x1f) << 1;
}

#pragma thumb reset
