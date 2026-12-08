#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cfb2c(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[4]) & ~bank;
    data_02129524.bank[4] = bank;
    switch (bank) {
    case 0:
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8b;
    case 0x20:
        *(vu8 *)0x04000245 = 0x83;
        break;
    case 0x40:
        *(vu8 *)0x04000246 = 0x83;
        break;
    case 0x70:
        *(vu8 *)0x04000246 = 0x9b;
    case 0x30:
        *(vu8 *)0x04000245 = 0x93;
    case 0x10:
        *(vu8 *)0x04000244 = 0x83;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
