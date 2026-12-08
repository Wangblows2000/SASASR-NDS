#include <nitro/types.h>
#include <w47/vram.h>

#pragma thumb on

extern W47_VramSlot data_021294e8;
s32 func_020cfe30(void);

void func_020cf374(void) {
    s32 bank = func_020cfe30();
    data_021294e8.bank = bank;
    switch (bank) {
    case 0:
        break;
    case 0x10:
        data_021294e8.addr = 0x06880000;
        data_021294e8.offset = 0;
        break;
    case 0x40:
        data_021294e8.addr = 0x06894000;
        data_021294e8.offset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        data_021294e8.addr = 0x06890000;
        data_021294e8.offset = 0;
        break;
    }
}

#pragma thumb reset
