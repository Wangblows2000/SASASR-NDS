#include <nitro/types.h>
#include <w47/vrambank.h>

#pragma thumb on

/* maps VRAM bank C and/or D (4, 8) to the ARM7 */
void func_020cfc3c(s32 bank) {
    data_02129524.lock = (data_02129524.lock | data_02129524.bank[2]) & ~bank;
    data_02129524.bank[2] = bank;
    switch (bank) {
    case 12:
        *(vu8 *)0x04000243 = 0x8a;
        *(vu8 *)0x04000242 = 0x82;
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x82;
        break;
    case 8:
        *(vu8 *)0x04000243 = 0x82;
        break;
    case 0:
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
