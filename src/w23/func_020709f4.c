#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210c09c[];
void func_02070a4c(const void *src, u8 *out);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);

void func_020709f4(const void *src, void *dst) {
    u8 buf[0x18];
    func_02070a4c(src, buf);
    if (func_020e1324(buf, data_0210c09c, 8) == 0) {
        func_020d5208(buf + 8, dst, 10);
    }
}

#pragma thumb reset
