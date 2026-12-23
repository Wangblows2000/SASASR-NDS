#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_vramcnt.h"

typedef struct UnkVram_020cfa30 UnkVram_020cfa30;
typedef struct UnkVram_02129524 UnkVram_02129524;

struct UnkVram_02129524 {
    u16 lock;  /* 0x0 */
    u16 tex;   /* 0x2 */
};

struct UnkVram_020cfa30 {
    u16 lock;  /* 0x0 */
    u16 pad2[3];
    u16 clr;   /* 0x8 */
};

#pragma thumb on

void GX_VRAMCNT_SetLCDC_(u32 mask) {
    if (mask & 0x001) {
        *(vu8 *)0x04000240 = 0x80;
    }
    if (mask & 0x002) {
        *(vu8 *)0x04000241 = 0x80;
    }
    if (mask & 0x004) {
        *(vu8 *)0x04000242 = 0x80;
    }
    if (mask & 0x008) {
        *(vu8 *)0x04000243 = 0x80;
    }
    if (mask & 0x010) {
        *(vu8 *)0x04000244 = 0x80;
    }
    if (mask & 0x020) {
        *(vu8 *)0x04000245 = 0x80;
    }
    if (mask & 0x040) {
        *(vu8 *)0x04000246 = 0x80;
    }
    if (mask & 0x080) {
        *(vu8 *)0x04000248 = 0x80;
    }
    if (mask & 0x100) {
        *(vu8 *)0x04000249 = 0x80;
    }
}

#define VRAMCNT_A (*(volatile u8 *)0x04000240)
#define VRAMCNT_B (*(volatile u8 *)0x04000241)
#define VRAMCNT_C (*(volatile u8 *)0x04000242)
#define VRAMCNT_D (*(volatile u8 *)0x04000243)
#define VRAMCNT_E (*(volatile u8 *)0x04000244)
#define VRAMCNT_F (*(volatile u8 *)0x04000245)
#define VRAMCNT_G (*(volatile u8 *)0x04000246)

void GX_SetBankForBG(int bank) {
    (*(UnkVram_02129524 *)gGXState).lock = (u16)(((*(UnkVram_02129524 *)gGXState).lock | (*(UnkVram_02129524 *)gGXState).tex) & ~bank);
    (*(UnkVram_02129524 *)gGXState).tex = (u16)bank;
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
    GX_VRAMCNT_SetLCDC_((*(UnkVram_02129524 *)gGXState).lock);
}

void GX_SetBankForOBJ(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[1]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[1] = bank;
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
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

void GX_SetBankForBGExtPltt(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[6]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[6] = bank;
    switch (bank) {
    case 0x10:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000244 = 0x84;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000246 = 0x8c;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8c;
    case 0x20:
        *(vu8 *)0x04000245 = 0x84;
        *(vu32 *)0x04000000 |= 0x40000000;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

void GX_SetBankForOBJExtPltt(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[7]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[7] = bank;
    switch (bank) {
    case 0x20:
        *(vu32 *)0x04000000 |= 0x80000000;
        *(vu8 *)0x04000245 = 0x85;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x80000000;
        *(vu8 *)0x04000246 = 0x85;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x80000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

#define DISP3DCNT (*(volatile u16 *)0x04000060)

void GX_SetBankForTex(int bank) {
    (*(UnkVram_020cfa30 *)gGXState).lock = (u16)(((*(UnkVram_020cfa30 *)gGXState).lock | (*(UnkVram_020cfa30 *)gGXState).clr) & ~bank);
    (*(UnkVram_020cfa30 *)gGXState).clr = (u16)bank;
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
    GX_VRAMCNT_SetLCDC_((*(UnkVram_020cfa30 *)gGXState).lock);
}

void GX_SetBankForTexPltt(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[4]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[4] = bank;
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
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

void GX_SetBankForClearImage(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[5]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[5] = bank;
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
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

/* maps VRAM bank C and/or D (4, 8) to the ARM7 */
void GX_SetBankForARM7(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[2]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[2] = bank;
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
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

#pragma thumb reset

