#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cfd4c(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[10]) & ~bank;
    data_02129524.bank[10] = bank;
    switch (bank) {
    case 0x80:
        *(vu32 *)0x04001000 |= 0x40000000;
        *(vu8 *)0x04000248 = 0x82;
        break;
    case 0:
        *(vu32 *)0x04001000 &= ~0x40000000;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
