#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cfcac(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[8]) & ~bank;
    data_02129524.bank[8] = bank;
    switch (bank) {
    case 0:
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x84;
        break;
    case 0x180:
        *(vu8 *)0x04000249 = 0x81;
        /* fallthrough */
    case 0x80:
        *(vu8 *)0x04000248 = 0x81;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
