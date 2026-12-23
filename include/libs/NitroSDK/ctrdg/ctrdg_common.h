#ifndef LIBS_NITROSDK_CTRDG_CTRDG_COMMON_H
#define LIBS_NITROSDK_CTRDG_CTRDG_COMMON_H

#include <nitro/types.h>
#include "base.h"

typedef struct CTRDGHeader CTRDGHeader;
typedef struct CTRDGLockByProc CTRDGLockByProc;
typedef struct CTRDGRomCycle CTRDGRomCycle;

typedef enum OSIntrMode {
    OS_INTRMODE_ENABLE = 0,
    OS_INTRMODE_DISABLE_FIQ = 64,
    OS_INTRMODE_DISABLE_IRQ = 128
} OSIntrMode;

struct CTRDGHeader {
    /* 000 */ u32 startAddress;
    /* 004 */ u8 nintendoLogo[0x9c];  /* filled from the BIOS at ffff0020, not from the cartridge */
    /* 0a0 */ u8 titleName[12];
    /* 0ac */ u32 gameCode;
    /* 0b0 */ u16 makerCode;
    /* 0b2 */ u8 isRomCode;  /* CTRDG_IS_ROM_CODE */
    /* 0b3 */ u8 machineCode;
    /* 0b4 */ u8 deviceType;
    /* 0b5 */ u8 exLsiID[3];
    /* 0b8 */ u8 reserved[4];
    /* 0bc */ u8 softVersion;
    /* 0bd */ u8 complement;
    /* 0be */ u16 moduleID;
};

struct CTRDGLockByProc {
    /* 000 */ BOOL locked;  /* the ARM9 already owned the lock (bit 40h of the owner word) */
    /* 004 */ OSIntrMode irq;  /* interrupt state to restore */
};

struct CTRDGRomCycle {
    /* 000 */ u32 c1;  /* EXMEMCNT 04000204 bits 2-3, first access; 3 while testing */
    /* 004 */ u32 c2;  /* EXMEMCNT bit 4, second access; 0 while testing. It is not the phi clock */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 CTRDGi_EnableFlag;
extern u8 CTRDGi_Work[];

void CpuSet(const void *src, void *dst, u32 ctrl);
s32 CTRDGi_IsExistingAtInit(void);
void CTRDGi_InitCommon(void);
s32 CTRDG_IsBitID(s32 p0);
s32 CTRDGi_IsBitIDAtInit(s32 p0);
BOOL CTRDG_IsExisting(void);
void CTRDGi_ChangeLatestAccessCycle(u8 *p0);
void CTRDGi_RestoreAccessCycle(volatile CTRDGRomCycle *p);
void CTRDGi_LockByProcessor(u16 id, CTRDGRomCycle *l);
void CTRDGi_UnlockByProcessor(s32 p0, u8 *p1);
void CTRDGi_SendtoPxi(u32 data);
void CTRDG_Enable(u32 enable);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CTRDG_CTRDG_COMMON_H */
