#ifndef LIBS_NITROSDK_FS_FS_ROM_H
#define LIBS_NITROSDK_FS_FS_ROM_H

#include <nitro/types.h>
#include "base.h"

typedef struct CARDRomRegion CARDRomRegion;

struct CARDRomRegion {
    /* 000 */ u32 offset;  /* 0 or ffffffff = no table */
    /* 004 */ u32 length;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02113a70[];
extern char data_02113a74[];
extern u8 fsi_default_dma_no[];
extern u8 fsi_arc_rom[];

s32 FSi_IsUnreadableRomOffset(void);
void FSi_OnRomReadDone(s32 p0);
s32 FSi_ReadRomCallback(s32 p0, s32 p1, s32 p2, s32 p3);
s32 FSi_RomArchiveProc(void *arc, u32 cmd);
u32 FSi_EmptyArchiveProc(void *o, s32 a);
s32 FSi_ReadDummyCallback(void);
s32 FSi_WriteDummyCallback(void);
s32 func_020cc524(void);
void FSi_InitRom(u32 dma);
s32 FS_SetDefaultDMA(s32 p0);
void FS_TryLoadTable(s32 p0, s32 p1);
void FS_CreateFileFromRom(s32 p0, s32 p1, s32 p2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_ROM_H */
