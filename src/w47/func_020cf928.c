#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cf928(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[6]) & ~bank;
    data_02129524.bank[6] = bank;
    switch (bank) {
    case 0x10:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000244 = 0x84;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000246 = 0x8c;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8c;
    case 0x20:
        *(vu8 *)0x04000245 = 0x84;
        *(vu32 *)0x04000000 |= 0x40000000;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x40000000;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
