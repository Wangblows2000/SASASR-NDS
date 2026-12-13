#include <nitro/types.h>
#include <w48/gxdma.h>

#pragma thumb on

void func_020d64c0(u32 mask);
void func_020d6360(u32 mask, void *handler);


void func_020d4f6c(void) {
    GxDmaCb_w48 cb;
    void *arg;
    func_020d64c0(0x200000);
    {
        u32 m = *(volatile u32 *)&data_0212967c.fifoIrq;
        *(vu32 *)0x04000600 = (*(vu32 *)0x04000600 & 0x3fffffff) | (m << 30);
    }
    func_020d6360(0x200000, data_0212967c.handler);
    data_0212967c.busy = FALSE;
    cb = data_0212967c.cb;
    arg = data_0212967c.arg;
    if (cb) {
        cb(arg);
    }
}

#pragma thumb reset
