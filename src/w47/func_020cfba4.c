#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cfba4(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[5]) & ~bank;
    data_02129524.bank[5] = bank;
    switch (bank) {
    case 3:
        *(vu8 *)0x04000240 = 0x93;
    case 2:
        *(vu8 *)0x04000241 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 12:
        *(vu8 *)0x04000242 = 0x93;
    case 8:
        *(vu8 *)0x04000243 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 0:
        *(vu16 *)0x04000060 &= 0xbfff;
        break;
    case 1:
        *(vu8 *)0x04000240 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
