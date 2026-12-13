#include <nitro/types.h>

#pragma thumb on

typedef struct UnkVram_02129524 {
    u16 lock;  /* 0x0 */
    u16 tex;   /* 0x2 */
} UnkVram_02129524;

extern UnkVram_02129524 data_02129524;

void func_020cf68c(u16 mask);

#define VRAMCNT_A (*(volatile u8 *)0x04000240)
#define VRAMCNT_B (*(volatile u8 *)0x04000241)
#define VRAMCNT_C (*(volatile u8 *)0x04000242)
#define VRAMCNT_D (*(volatile u8 *)0x04000243)
#define VRAMCNT_E (*(volatile u8 *)0x04000244)
#define VRAMCNT_F (*(volatile u8 *)0x04000245)
#define VRAMCNT_G (*(volatile u8 *)0x04000246)

void func_020cf720(int bank) {
    data_02129524.lock = (u16)((data_02129524.lock | data_02129524.tex) & ~bank);
    data_02129524.tex = (u16)bank;
    switch (bank) {
    case 8:
        VRAMCNT_D = 0x81;
        break;
    case 12:
        VRAMCNT_D = 0x89;
    case 4:
        VRAMCNT_C = 0x81;
        break;
    case 14:
        VRAMCNT_D = 0x91;
    case 6:
        VRAMCNT_C = 0x89;
    case 2:
        VRAMCNT_B = 0x81;
        break;
    case 15:
        VRAMCNT_D = 0x99;
    case 7:
        VRAMCNT_C = 0x91;
    case 3:
        VRAMCNT_B = 0x89;
    case 1:
        VRAMCNT_A = 0x81;
        break;
    case 11:
        VRAMCNT_A = 0x81;
        VRAMCNT_B = 0x89;
        VRAMCNT_D = 0x91;
        break;
    case 13:
        VRAMCNT_D = 0x91;
    case 5:
        VRAMCNT_A = 0x81;
        VRAMCNT_C = 0x89;
        break;
    case 9:
        VRAMCNT_A = 0x81;
        VRAMCNT_D = 0x89;
        break;
    case 10:
        VRAMCNT_B = 0x81;
        VRAMCNT_D = 0x89;
        break;
    case 0x70:
        VRAMCNT_G = 0x99;
    case 0x30:
        VRAMCNT_F = 0x91;
    case 0x10:
        VRAMCNT_E = 0x81;
        break;
    case 0x50:
        VRAMCNT_G = 0x91;
        VRAMCNT_E = 0x81;
        break;
    case 0x60:
        VRAMCNT_G = 0x89;
    case 0x20:
        VRAMCNT_F = 0x81;
        break;
    case 0x40:
        VRAMCNT_G = 0x81;
        break;
    case 0:
    default:
        break;
    }
    func_020cf68c(data_02129524.lock);
}

#pragma thumb reset
