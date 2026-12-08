#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cfd9c(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[11]) & ~bank;
    data_02129524.bank[11] = bank;
    switch (bank) {
    case 0x100:
        *(vu32 *)0x04001000 |= 0x80000000;
        *(vu8 *)0x04000249 = 0x83;
        break;
    case 0:
        *(vu32 *)0x04001000 &= ~0x80000000;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
