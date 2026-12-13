#include <nitro/types.h>

typedef struct UnkWork_020deb64 {
    u32 f00;    /* 0x00 */
    u32 f04;    /* 0x04 */
    u8 pad08[8];
    u32 f10;    /* 0x10 */
} UnkWork_020deb64;

s32 func_020ddf50(u32 a, u32 b);
void func_020de114(u32 idx, u32 v);
void func_020de5e8(void);
UnkWork_020deb64 *func_020de228(void);
s32 func_020de16c(u16 cmd, u16 n, ...);

#pragma thumb on

s32 func_020deb64(u32 a, u32 cb, u32 b, u32 arg) {
    s32 r = func_020ddf50(a, b);
    if (r == 0) {
        UnkWork_020deb64 *w;
        func_020de114(0, cb);
        func_020de5e8();
        w = func_020de228();
        r = func_020de16c(0, 4, w->f00, w->f04, w->f10, arg);
        if (r == 0) {
            r = 2;
        }
    }
    return r;
}

#pragma thumb reset
