#ifndef LIBS_NITROSDK_CARD_CARD_ROM_H
#define LIBS_NITROSDK_CARD_CARD_ROM_H

#include <nitro/types.h>
#include "base.h"

typedef struct CARDDmaReadInfo CARDDmaReadInfo;
typedef struct CARDRomStat CARDRomStat;
typedef struct FSDateTime FSDateTime;

struct CARDDmaReadInfo {
    /* 000 */ u32 pad_0;
    /* 004 */ void (*callback)(void *arg);  /* CARDi_ReadEnd */
    /* 008 */ void *arg;
    /* 00c */ u32 src;  /* ROM offset */
    /* 010 */ u32 dst;
    /* 014 */ u32 len;
    /* 018 */ u32 unk_18;  /* set to 0 */
};

struct CARDRomStat {
    /* 000 */ u32 base;  /* added to every ROM offset, 0 */
    /* 004 */ BOOL isIcFlushEnabled;  /* instruction cache handling before a read, 0 here */
    /* 008 */ CARDDmaReadInfo *request;  /* running DMA read */
    /* 00c */ u32 (*readFunc)(void *userdata, void *dst, u32 src, u32 len);  /* CARDi_ReadRomWithCPU */
    /* 010 */ CARDDmaReadInfo dmaRead;
};

struct FSDateTime {
    /* 000 */ u32 year;
    /* 004 */ u32 month;
    /* 008 */ u32 day;
    /* 00c */ u32 hour;
    /* 010 */ u32 minute;
    /* 014 */ u32 second;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sCachedPageOffset_card_rom;
extern u8 data_02128f90[];
extern u8 sOwnSignature_card_rom[];
extern u8 sCachePage_card_rom[];
extern u8 OSi_IsThreadInitialized[];

void CARDi_SetRomOp(u32 hi, u32 lo);
void CARDi_SetRomOpReadPage1(s32 p0);
u32 CARDi_ReadRomIDCore(void);
u32 CARDi_ReadRomStatusCore(void);
void CARDi_RefreshRom(u32 mask);
void CARDi_RefreshRomCore(void);
u32 CARDi_ReadRomWithCPU(void *unused, void *dst, u32 src, u32 len);
void CARDi_OnReadCard(void);
void CARDi_ReadRomWithDMA(FSDateTime *req);
void CARDi_ReadEnd(void);
BOOL CARDi_IsRomDmaAvailable(u32 dma, u32 src, u32 dst, u32 len);
void CARDi_ReadRomSyncCore(s32 p0);
void CARDi_ReadRom(u32 dma, u32 src, u32 dst, u32 len, void (*cb)(void *), void *arg, BOOL async);
void CARDi_InitRom(void);
void CARD_WaitRomAsync(void);
s32 CARDi_GetOwnSignature(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_ROM_H */
