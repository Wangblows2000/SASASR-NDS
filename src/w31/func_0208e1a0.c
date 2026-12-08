#include <nitro/types.h>

#pragma thumb on

void func_020cfc94(u32);
void func_020d50b8(u32 v, void *dst, u32 size);
void func_020d003c(void);

void func_0208e1a0(void) {
    func_020cfc94(0x1f3);
    func_020d50b8(0, (void *)0x06800000, 0x40000);
    func_020d50b8(0, (void *)0x06880000, 0x24000);
    func_020d003c();
    func_020d50b8(0x200, (void *)0x07000000, 0x400);
    func_020d50b8(0, (void *)0x05000000, 0x400);
    func_020d50b8(0x200, (void *)0x07000400, 0x400);
    func_020d50b8(0, (void *)0x05000400, 0x400);
}

#pragma thumb reset
