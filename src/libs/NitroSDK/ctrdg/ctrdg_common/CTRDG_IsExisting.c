#include <nitro/types.h>

typedef struct {
    u16 maker;
    u16 _2;
    u8 _4;
    struct {
        u8 detectable : 1;
        u8 pulledOut : 1;
        u8 rest : 6;
    } f5;
    u16 _6;
    u32 gameCode;     /* 0x08 */
} UnkCartInfo_020dff74;

typedef struct {
    u8 _0[0xac];
    u32 gameCode;     /* 0xac */
    u8 _b0[2];
    u8 fixed;         /* 0xb2 */
    u8 _b3[0xbe - 0xb3];
    u16 maker;        /* 0xbe */
} UnkRomHeader_020dff74;

typedef struct {
    u32 locked;
    u32 irq;
} UnkLock_020dff74;

typedef struct {
    u32 speed;
    u32 phi;
} UnkSave_020dff74;

typedef struct {
    u8 _0[6];
    u16 lockId;
} UnkState_020dff74;

extern UnkState_020dff74 CTRDGi_EnableFlag;

BOOL CTRDGi_IsExistingAtInit(void);
void CTRDGi_LockByProcessor(u16 id, UnkLock_020dff74 *l);
void CTRDGi_ChangeLatestAccessCycle(UnkSave_020dff74 *s);
void CTRDGi_RestoreAccessCycle(UnkSave_020dff74 *s);
void CTRDGi_UnlockByProcessor(u16 id, UnkLock_020dff74 *l);

#define CART_INFO ((UnkCartInfo_020dff74 *)0x02fffc30)

#pragma thumb on
BOOL CTRDG_IsExisting(void) {
    BOOL ret = TRUE;
    UnkLock_020dff74 lock;
    UnkSave_020dff74 save;
    u8 fixed;
    UnkCartInfo_020dff74 *info = CART_INFO;
    UnkRomHeader_020dff74 *rom = (UnkRomHeader_020dff74 *)0x08000000;

    if (!CTRDGi_IsExistingAtInit()) {
        return FALSE;
    }
    if (info->f5.pulledOut == 1) {
        return FALSE;
    }
    CTRDGi_LockByProcessor(CTRDGi_EnableFlag.lockId, &lock);
    CTRDGi_ChangeLatestAccessCycle(&save);
    fixed = rom->fixed;
    if ((fixed == 0x96 && info->maker != rom->maker) ||
        (fixed != 0x96 && info->maker != *(vu16 *)0x0801fffe) ||
        (info->gameCode != rom->gameCode && info->f5.detectable)) {
        info->f5.pulledOut = 1;
        ret = FALSE;
    }
    CTRDGi_RestoreAccessCycle(&save);
    CTRDGi_UnlockByProcessor(CTRDGi_EnableFlag.lockId, &lock);
    return ret;
}
#pragma thumb reset
