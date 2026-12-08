#include <nitro/types.h>

#pragma thumb on

void func_020d74c0(void);
void func_020d7510(u32 addr, u32 size);
void func_020d74f4(u32 addr, u32 size);
void func_020d7550(void);

void func_020c98f8(u32 addr, u32 size, u32 limit) {
    u32 ofs;
    if (size >= limit) {
        func_020d74c0();
        return;
    }
    ofs = addr & 0x1f;
    if (ofs != 0) {
        addr -= ofs;
        func_020d7510(addr, 0x20);
        func_020d7510(addr + size, 0x20);
        size += 0x20;
    }
    func_020d74f4(addr, size);
    func_020d7550();
}

#pragma thumb reset
