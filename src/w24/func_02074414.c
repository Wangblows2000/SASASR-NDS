#include <nitro/types.h>

#pragma thumb on

void func_020d7510(void *p, u32 n);
BOOL func_020d88b8(u32 id, u32 v);
void func_020d886c(u32 id, void (*cb)(void));
s32 func_020740cc(u32 cmd, u32 addr, u32 size, void *buf);
void WaitByLoop(s32 n);
void func_020744d0(void);

void func_02074414(u32 addr, u32 size, void *buf) {
    while (!func_020d88b8(4, 1)) {
    }
    func_020d886c(4, func_020744d0);
    func_020d7510(buf, size);
    for (;;) {
        if (func_020740cc(2, addr, size, buf) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
}

#pragma thumb reset
