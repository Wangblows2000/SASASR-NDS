#include <nitro/types.h>

#pragma thumb on

typedef struct UnkVram_020cfa30 {
    u16 lock;  /* 0x0 */
    u16 pad2[3];
    u16 clr;   /* 0x8 */
} UnkVram_020cfa30;

extern UnkVram_020cfa30 data_02129524;

void func_020cf68c(u16 mask);

#define VRAMCNT_A (*(volatile u8 *)0x04000240)
#define VRAMCNT_B (*(volatile u8 *)0x04000241)
#define VRAMCNT_C (*(volatile u8 *)0x04000242)
#define VRAMCNT_D (*(volatile u8 *)0x04000243)
#define DISP3DCNT (*(volatile u16 *)0x04000060)

void func_020cfa30(int bank) {
    data_02129524.lock = (u16)((data_02129524.lock | data_02129524.clr) & ~bank);
    data_02129524.clr = (u16)bank;
    if (bank == 0) {
        DISP3DCNT &= 0xcffe;
    } else {
        DISP3DCNT = (DISP3DCNT & ~0x3000) | 1;
        switch (bank) {
        case 5:
            VRAMCNT_A = 0x83;
            VRAMCNT_C = 0x8b;
            break;
        case 9:
            VRAMCNT_A = 0x83;
            VRAMCNT_D = 0x8b;
            break;
        case 10:
            VRAMCNT_B = 0x83;
            VRAMCNT_D = 0x8b;
            break;
        case 11:
            VRAMCNT_A = 0x83;
            VRAMCNT_B = 0x8b;
            VRAMCNT_D = 0x93;
            break;
        case 13:
            VRAMCNT_A = 0x83;
            VRAMCNT_C = 0x8b;
            VRAMCNT_D = 0x93;
            break;
        case 8:
            VRAMCNT_D = 0x83;
            break;
        case 12:
            VRAMCNT_D = 0x8b;
        case 4:
            VRAMCNT_C = 0x83;
            break;
        case 14:
            VRAMCNT_D = 0x93;
        case 6:
            VRAMCNT_C = 0x8b;
        case 2:
            VRAMCNT_B = 0x83;
            break;
        case 15:
            VRAMCNT_D = 0x9b;
        case 7:
            VRAMCNT_C = 0x93;
        case 3:
            VRAMCNT_B = 0x8b;
        case 1:
            VRAMCNT_A = 0x83;
            break;
        case 0:
        default:
            break;
        }
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
