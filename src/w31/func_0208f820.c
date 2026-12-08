#include <nitro/types.h>

#pragma thumb on

u8 func_0208f754(u32, u8 *, u8 *, char *);
u32 func_020e378c(const char *);
s32 func_020755c8(const char *, u32, u32, s32);

u8 func_0208f820(u32 a0, u8 *a1, u8 *a2, u32 a3, s32 *out) {
    char buf[0x100];
    u8 r = func_0208f754(a0, a1, a2, buf);
    if (r == 0) {
        *out = -1;
        return r;
    }
    *out = func_020755c8(buf, func_020e378c(buf), 0, 0);
    if (a3 == 0 || *out == -1) {
        return r;
    }
    func_020755c8(buf, func_020e378c(buf), a3, *out);
    return r;
}

#pragma thumb reset
