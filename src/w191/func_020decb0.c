#include <nitro/types.h>

typedef struct {
    u8 _0[0x14c];
    u32 f14c;
    u16 f150;
} UnkWork_020decb0;

UnkWork_020decb0 *func_020de228(void);
s32 func_020de274(u32 n, u32 a);
void func_020de114(u32 cmd, void *cb);
s32 func_020de16c(u32 cmd, u32 n, ...);

#pragma thumb on
s32 func_020decb0(void *cb, u32 arg) {
    s32 r;
    UnkWork_020decb0 *w;

    r = func_020de274(1, 2);
    if (r != 0) {
        return r;
    }
    w = func_020de228();
    w->f150 = 0;
    w->f14c = 0;
    func_020de114(8, cb);
    r = func_020de16c(8, 1, arg);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
