#include <nitro/types.h>
#include <w188/pm.h>

void func_020d87bc(void);
BOOL func_020d88b8(u32 tag, u32 flag);
void func_020d886c(u32 tag, void (*cb)(u32, u32, BOOL));
void func_020da304(u32 tag, u32 data, BOOL err);
void WaitByLoop(s32 n);

#pragma thumb on
void func_020da2a8(void) {
    u32 v;
    if (data_0212b6e0.init) {
        return;
    }
    data_0212b6e0.init = 1;
    data_0212b6e0.busy = 0;
    data_0212b6e0.cb = NULL;
    func_020d87bc();
    while (!func_020d88b8(8, 1)) {
        WaitByLoop(100);
    }
    func_020d886c(8, func_020da304);
    v = *(volatile u32 *)0x02fffc3c;
    data_0212b6e0.onTime = v;
    data_0212b6e0.offTime = v;
}
#pragma thumb reset
