#include <nitro/types.h>

typedef struct UnkWork_020dea9c {
    u32 f00;    /* 0x00 */
    u32 f04;    /* 0x04 */
    u8 pad08[8];
    u32 f10;    /* 0x10 */
} UnkWork_020dea9c;

s32 func_020de274(u32 n, ...);
void func_020de114(u32 idx, u32 v);
void func_020de5e8(void);
UnkWork_020dea9c *func_020de228(void);
s32 func_020de16c(u16 cmd, u16 n, ...);

#pragma thumb on

s32 func_020dea9c(u32 cb, u32 arg) {
    s32 r = func_020de274(1, 0);
    if (r == 0) {
        UnkWork_020dea9c *w;
        func_020de114(3, cb);
        func_020de5e8();
        w = func_020de228();
        r = func_020de16c(3, 4, w->f00, w->f04, w->f10, arg);
        if (r == 0) {
            r = 2;
        }
    }
    return r;
}

#pragma thumb reset
