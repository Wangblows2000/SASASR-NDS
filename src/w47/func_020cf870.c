#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

void func_020cf870(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[1]) & ~bank;
    data_02129524.bank[1] = bank;
    switch (bank) {
    case 0:
        break;
    case 3:
        *(vu8 *)0x04000241 = 0x8a;
    case 1:
        *(vu8 *)0x04000240 = 0x82;
        break;
    case 2:
        *(vu8 *)0x04000241 = 0x82;
        break;
    case 0x70:
        *(vu8 *)0x04000246 = 0x9a;
    case 0x30:
        *(vu8 *)0x04000245 = 0x92;
    case 0x10:
        *(vu8 *)0x04000244 = 0x82;
        break;
    case 0x50:
        *(vu8 *)0x04000246 = 0x92;
        *(vu8 *)0x04000244 = 0x82;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8a;
    case 0x20:
        *(vu8 *)0x04000245 = 0x82;
        break;
    case 0x40:
        *(vu8 *)0x04000246 = 0x82;
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
