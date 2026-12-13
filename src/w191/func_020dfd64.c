#include <nitro/types.h>

s32 func_020de248(void);
void func_020de114(u32 cmd, void *cb);
s32 func_020de16c(u32 cmd, u32 n, ...);

#pragma thumb on
s32 func_020dfd64(void *cb, u32 a, u32 b, u32 c, u16 d) {
    s32 r;

    r = func_020de248();
    if (r != 0) {
        return r;
    }
    func_020de114(0x1d, cb);
    r = func_020de16c(0x1d, 4, a, b, c, d);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
