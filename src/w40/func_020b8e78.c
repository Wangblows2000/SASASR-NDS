#include <nitro/types.h>

extern const char data_02113720[];
void func_020d5208(const void *src, void *dst, u32 n);
void func_020b8ec8(u32 addr, u8 *out);
s32 func_020d683c(char *dst, u32 size, const char *fmt, ...);

#pragma thumb on

char *func_020b8e78(s32 af, const void *src, char *dst, u32 size) {
    u32 addr;
    u8 b[4];

    if (af != 2) {
        return NULL;
    }
    if (size < 16) {
        return NULL;
    }
    func_020d5208(src, &addr, 4);
    func_020b8ec8(addr, b);
    func_020d683c(dst, 16, data_02113720, b[3], b[2], b[1], b[0]);
    return dst;
}

#pragma thumb reset
