#include <nitro/types.h>

void func_02070a4c(const void *src, u8 *out);
void func_02070adc(u8 *buf, void *b);

#pragma thumb on
void func_020709d8(const void *a, void *b) {
    u8 buf[0x18];
    func_02070a4c(a, buf);
    func_02070adc(buf, b);
}
#pragma thumb reset
