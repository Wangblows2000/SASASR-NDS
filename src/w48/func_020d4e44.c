#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d4dfc(u32 ch, u32 src, u32 size, u32 mode);
void func_020d4cb8(u32 ch);
void *func_020d63bc(u32 mask);
void func_020d6360(u32 mask, void *handler);
void func_020d649c(u32 mask);
void func_020d4eec(void);

void func_020d4e44(u32 ch, u32 src, u32 size, GxDmaCb_w48 cb, void *arg) {
    s32 e;
    if (size == 0) {
        if (cb) {
            cb(arg);
        }
        return;
    }
    while (data_0212967c.busy) {
    }
    while (!(((*(vu32 *)0x04000600 & 0x07000000) >> 24) & 2)) {
    }
    data_0212967c.busy = TRUE;
    data_0212967c.ch = ch;
    data_0212967c.src = src;
    data_0212967c.size = size;
    data_0212967c.cb = cb;
    data_0212967c.arg = arg;
    func_020d4dfc(ch, src, size, 0);
    func_020d4cb8(ch);
    e = func_020d83fc();
    data_0212967c.fifoIrq = (*(vu32 *)0x04000600 & 0xc0000000) >> 30;
    data_0212967c.handler = func_020d63bc(0x200000);
    *(vu32 *)0x04000600 = (*(vu32 *)0x04000600 & 0x3fffffff) | 0x40000000;
    func_020d6360(0x200000, func_020d4eec);
    func_020d649c(0x200000);
    func_020d4eec();
    func_020d8410(e);
}

#pragma thumb reset
