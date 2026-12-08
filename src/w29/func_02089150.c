#include <nitro/types.h>

#pragma thumb on

void func_020d5174(void *dst, u8 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020e49ac(const u8 *s);

void func_02089150(const u8 *src, u8 *dst) {
    u8 buf[4];
    s32 i;
    s32 j;
    func_020d5174(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        func_020d5208(src + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = ' ';
        }
        dst[i] = func_020e49ac(buf);
    }
}

#pragma thumb reset
