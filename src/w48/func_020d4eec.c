#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

void func_01fff9a8(u32 ch, u32 src, u32 dest, u32 ctrl, u32 flags);
void func_020d6418(u32 ch, void (*cb)(void), void *arg);
void func_020d64e4(u32 mask);
void func_020d4f6c(void);

void func_020d4eec(void) {
    u32 src;
    u32 n = data_0212967c.size;
    if (n == 0) {
        return;
    }
    if (n >= 0x1d8) {
        n = 0x1d8;
    }
    src = data_0212967c.src;
    data_0212967c.size -= n;
    data_0212967c.src = src + n;
    if (data_0212967c.size == 0) {
        func_020d6418(data_0212967c.ch, func_020d4f6c, NULL);
        func_01fff9a8(data_0212967c.ch, src, 0x04000400, 0xc4400000 | (n >> 2), 0);
        func_020d64e4(0x200000);
    } else {
        func_01fff9a8(data_0212967c.ch, src, 0x04000400, 0x84400000 | (n >> 2), 0);
        func_020d64e4(0x200000);
    }
}

#pragma thumb reset
