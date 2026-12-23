#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/os/os_vramExclusive.h"

#pragma thumb on

void GX_SetBankForSubBG(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[8]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[8] = bank;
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
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

void GX_SetBankForSubOBJ(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[9]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[9] = bank;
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
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

void GX_SetBankForSubBGExtPltt(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[10]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[10] = bank;
    switch (bank) {
    case 0x80:
        *(vu32 *)0x04001000 |= 0x40000000;
        *(vu8 *)0x04000248 = 0x82;
        break;
    case 0:
        *(vu32 *)0x04001000 &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

void GX_SetBankForSubOBJExtPltt(s32 bank) {
    (*(W47_VramBanks *)gGXState).lock = ((*(W47_VramBanks *)gGXState).lock | (*(W47_VramBanks *)gGXState).bank[11]) & ~bank;
    (*(W47_VramBanks *)gGXState).bank[11] = bank;
    switch (bank) {
    case 0x100:
        *(vu32 *)0x04001000 |= 0x80000000;
        *(vu8 *)0x04000249 = 0x83;
        break;
    case 0:
        *(vu32 *)0x04001000 &= ~0x80000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_((*(W47_VramBanks *)gGXState).lock);
}

s32 resetBankForX_(u8 *p0) {
    s32 t0 = *(u16 *)p0;
    *(u16 *)p0 = 0;
    s32 t1 = (*(u16 *)gGXState | t0);
    *(u16 *)gGXState = t1;
    ((s32 (*)())GX_VRAMCNT_SetLCDC_)(t0, t1);
    return t0;
}

void GX_ResetBankForBG(void) {
    resetBankForX_(data_02129526);
}

void GX_ResetBankForOBJ(void) {
    resetBankForX_(data_02129528);
}

void GX_ResetBankForBGExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0xbfffffff & t0);
    ((s32 (*)())resetBankForX_)(data_02129532, t0, 0x4000000);
}

void GX_ResetBankForOBJExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0x7fffffff & t0);
    ((s32 (*)())resetBankForX_)(data_02129534, t0, 0x4000000);
}

void GX_ResetBankForTex(void) {
    resetBankForX_(data_0212952c);
}

void GX_ResetBankForTexPltt(void) {
    resetBankForX_(data_0212952e);
}

void GX_ResetBankForSubBG(void) {
    resetBankForX_(data_02129536);
}

void GX_ResetBankForSubOBJ(void) {
    resetBankForX_(data_02129538);
}

void GX_ResetBankForSubBGExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0xbfffffff & t0);
    ((s32 (*)())resetBankForX_)(data_0212953a, t0, 0x4001000);
}

void GX_ResetBankForSubOBJExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0x7fffffff & t0);
    ((s32 (*)())resetBankForX_)(data_0212953c, t0, 0x4001000);
}

u32 disableBankForX_(u16 *p) {
    u32 mask = *p;
    *p = 0;
    if (mask & 0x001) {
        *(vu8 *)0x04000240 = 0;
    }
    if (mask & 0x002) {
        *(vu8 *)0x04000241 = 0;
    }
    if (mask & 0x004) {
        *(vu8 *)0x04000242 = 0;
    }
    if (mask & 0x008) {
        *(vu8 *)0x04000243 = 0;
    }
    if (mask & 0x010) {
        *(vu8 *)0x04000244 = 0;
    }
    if (mask & 0x020) {
        *(vu8 *)0x04000245 = 0;
    }
    if (mask & 0x040) {
        *(vu8 *)0x04000246 = 0;
    }
    if (mask & 0x080) {
        *(vu8 *)0x04000248 = 0;
    }
    if (mask & 0x100) {
        *(vu8 *)0x04000249 = 0;
    }
    OSi_UnlockVram((u16)mask, GXi_VRamLockId);
    return mask;
}

void GX_DisableBankForBG(void) {
    disableBankForX_((u16 *)data_02129526);
}

void GX_DisableBankForOBJ(void) {
    disableBankForX_((u16 *)data_02129528);
}

void GX_DisableBankForBGExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0xbfffffff & t0);
    ((s32 (*)())disableBankForX_)(data_02129532, t0, 0x4000000);
}

void GX_DisableBankForOBJExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0x7fffffff & t0);
    ((s32 (*)())disableBankForX_)(data_02129534, t0, 0x4000000);
}

void GX_DisableBankForTex(void) {
    disableBankForX_((u16 *)data_0212952c);
}

void GX_DisableBankForTexPltt(void) {
    disableBankForX_((u16 *)data_0212952e);
}

void GX_DisableBankForClearImage(void) {
    disableBankForX_((u16 *)data_02129530);
}

void GX_DisableBankForARM7(void) {
    disableBankForX_((u16 *)data_0212952a);
}

void GX_DisableBankForLCDC(void) {
    disableBankForX_((u16 *)gGXState);
}

void GX_DisableBankForSubBG(void) {
    disableBankForX_((u16 *)data_02129536);
}

void GX_DisableBankForSubOBJ(void) {
    disableBankForX_((u16 *)data_02129538);
}

void GX_DisableBankForSubBGExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0xbfffffff & t0);
    ((s32 (*)())disableBankForX_)(data_0212953a, t0, 0x4001000);
}

void GX_DisableBankForSubOBJExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0x7fffffff & t0);
    ((s32 (*)())disableBankForX_)(data_0212953c, t0, 0x4001000);
}

s32 GX_GetBankForBGExtPltt(void) {
    return *(u16 *)((u8 *)gGXState + 0xe);
}

u32 func_020d00b8(u32 mask) {
    u32 size = 0;
    if (mask & 0x001) {
        size += 0x20000;
    }
    if (mask & 0x002) {
        size += 0x20000;
    }
    if (mask & 0x004) {
        size += 0x20000;
    }
    if (mask & 0x008) {
        size += 0x20000;
    }
    if (mask & 0x010) {
        size += 0x10000;
    }
    if (mask & 0x020) {
        size += 0x4000;
    }
    if (mask & 0x040) {
        size += 0x4000;
    }
    if (mask & 0x080) {
        size += 0x8000;
    }
    if (mask & 0x100) {
        size += 0x4000;
    }
    return size;
}

void GX_GetSizeOfBG(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0x2));
}

void GX_GetSizeOfOBJ(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0x4));
}

void GX_GetSizeOfTex(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0x8));
}

void GX_GetSizeOfTexPltt(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0xa));
}

void GX_GetSizeOfSubBG(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0x12));
}

void GX_GetSizeOfSubOBJ(void) {
    func_020d00b8(*(u16 *)((u8 *)gGXState + 0x14));
}

#pragma thumb reset

