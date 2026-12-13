#include <nitro/types.h>

extern u8 data_0212c200[];

s32 func_020de274(u32 n, ...);
void func_020de114(u32 cmd, void *cb);
s32 func_020de16c(u32 cmd, u32 n, ...);
void func_020d7510(void *p, u32 size);
void func_020d5058(const void *src, void *dst, u32 size);

#pragma thumb on
s32 func_020dfcc0(void *cb, const void *src, u32 len, u32 a, u16 b, u8 c) {
    s32 r;

    r = func_020de274(2, 7, 9);
    if (r != 0) {
        return r;
    }
    if (src == NULL) {
        return 6;
    }
    if (len > 0x70) {
        return 6;
    }
    func_020d5058(src, data_0212c200, len);
    func_020d7510(data_0212c200, len);
    func_020de114(0x18, cb);
    r = func_020de16c(0x18, 5, data_0212c200, len, a, b, c);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
