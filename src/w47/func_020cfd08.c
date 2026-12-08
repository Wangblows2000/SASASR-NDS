#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cfd08(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[9]) & ~bank;
    data_02129524.bank[9] = bank;
    switch (bank) {
    case 0:
        break;
    case 8:
        *(vu8 *)0x04000243 = 0x84;
        break;
    case 0x100:
        *(vu8 *)0x04000249 = 0x82;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
