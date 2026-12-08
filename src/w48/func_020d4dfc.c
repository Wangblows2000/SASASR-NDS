#include <nitro/types.h>

#pragma thumb on

void func_020d86f4(void);

void func_020d4dfc(u32 ch, u32 addr, u32 size, u32 dir) {
    u32 start;
    u32 end;
    if (ch != 0) {
        return;
    }
    start = addr & 0xff000000;
    switch (dir) {
    case 0:
        addr += size;
        break;
    case 0x00800000:
        addr -= size;
        break;
    }
    end = addr & 0xff000000;
    if (start == 0x04000000 || start >= 0x08000000 || end == 0x04000000 || end >= 0x08000000) {
        func_020d86f4();
    }
}

#pragma thumb reset
