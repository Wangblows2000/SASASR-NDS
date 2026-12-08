// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

void func_020b5760(s32 lock);
s32 func_020b5724(void);
void *func_020b57b0(u16 idx);
void func_020d5088(const void *src, void *dst, u32 n);

s32 func_02078690(u8 *buf, s32 max) {
    s32 n;
    s32 i;
    func_020b5760(1);
    n = func_020b5724();
    if (n > 0) {
        for (i = 0; i < n; i++) {
            if (i >= max) {
                break;
            }
            func_020d5088(func_020b57b0(i), buf, 0xc0);
            buf += 0xc0;
        }
    }
    func_020b5760(0);
    return n;
}

#pragma thumb reset
