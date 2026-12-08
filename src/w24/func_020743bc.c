#include <nitro/types.h>

#pragma thumb on

void func_020d74f4(void *p, u32 n);
BOOL func_020d88b8(u32 id, u32 v);
void func_020d886c(u32 id, void (*cb)(void));
s32 func_020740cc(u32 cmd, u32 addr, u16 size, void *buf);
void WaitByLoop(s32 n);
void func_020744d0(void);

BOOL func_020743bc(u32 addr, u32 size, void *buf) {
    func_020d74f4(buf, size);
    while (!func_020d88b8(4, 1)) {
    }
    func_020d886c(4, func_020744d0);
    for (;;) {
        if (func_020740cc(1, addr, size, buf) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
    func_020d74f4(buf, size);
    return TRUE;
}

#pragma thumb reset
