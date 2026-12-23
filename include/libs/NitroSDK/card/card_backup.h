#ifndef LIBS_NITROSDK_CARD_CARD_BACKUP_H
#define LIBS_NITROSDK_CARD_CARD_BACKUP_H

#include <nitro/types.h>
#include "base.h"

typedef struct CARDBackupSpec CARDBackupSpec;
typedef struct CARDiCommandArg CARDiCommandArg;
typedef struct CARDiCommon CARDiCommon;

struct CARDBackupSpec {
    /* 000 */ u32 total_size;
    /* 004 */ u32 sect_size;
    /* 008 */ u32 subsect_size;  /* 1000h for 32 Mbit FLASH, else 0 */
    /* 00c */ u32 page_size;
    /* 010 */ u32 addr_width;  /* 10 bytes of address in the SPI command */
    /* 014 */ u32 program_page;
    /* 018 */ u32 write_page;
    /* 01c */ u32 write_page_total;
    /* 020 */ u32 erase_chip;
    /* 024 */ u32 erase_chip_total;
    /* 028 */ u32 erase_sector;
    /* 02c */ u32 erase_sector_total;
    /* 030 */ u32 erase_subsector;
    /* 034 */ u32 erase_subsector_total;
    /* 038 */ u32 erase_page;
    /* 03c */ u8 initial_status;  /* ffh = no check */
    /* 03d */ u8 pad_3d[3];
    /* 040 */ u32 caps;  /* bit n = CARDRequest n is supported; 203fh always */
    /* 044 */ u32 pad_44;
};

struct CARDiCommandArg {
    /* 000 */ s32 result;  /* CARDResult */
    /* 004 */ u32 type;  /* backup type word */
    /* 008 */ u32 id;  /* not used here */
    /* 00c */ u32 src;
    /* 010 */ u32 dst;
    /* 014 */ u32 len;
    /* 018 */ CARDBackupSpec spec;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 cardi_common[];
extern u8 data_02128dc0[];
extern u8 data_02128e40[];
extern u8 sBackupCachePage_card_backup[];

void CARDi_RequestStreamCommandCore(CARDiCommon *ctx);
void CARDi_IdentifyBackupCore(s32 type);
void CARDi_IdentifyBackupTask(u8 *p0);
void CARDi_BeginBackupCommand(s32 p0, s32 p1, s32 p2);
BOOL CARDi_RequestStreamCommand(u32 page, u32 src, u32 dst, u32 cb, u32 arg, BOOL async, u32 len, u32 x, u32 y);
void CARD_IdentifyBackup(s32 p0);
s32 CARD_GetBackupType(void);
s32 CARD_GetBackupSectorSize(void);
void CARD_WaitBackupAsync(void);
void CARD_TryWaitBackupAsync(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CARD_CARD_BACKUP_H */
