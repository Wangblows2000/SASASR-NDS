#ifndef LIBS_DWC_UTIL_UTIL_FILE_H
#define LIBS_DWC_UTIL_UTIL_FILE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fs/fs_archive.h"

typedef struct DWCUtilFileWork DWCUtilFileWork;
typedef struct DWCUtilStack DWCUtilStack;
typedef struct FSArchive FSArchive;
typedef struct UnkHandle_0208c580 UnkHandle_0208c580;

struct DWCUtilFileWork {
    /* 000 */ void *tables;  /* FAT and FNT of the archive (FS_LoadArchiveTables) */
    /* 004 */ u8 slots[0x20][4];  /* 32 elements for the stack; the contents are never used */
    /* 084 */ DWCUtilStack *slotStack;  /* popped by Load, pushed by Unload: counts loaded files */
    /* 088 */ FSArchive archive;  /* size 5c, name "dwc" */
    /* 0e4 */ u16 lockId;  /* id for CARD_LockRom, 0 after shutdown */
    /* 0e6 */ u8 pad_e6[2];
};

struct UnkHandle_0208c580 {
    void *p;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char kArchiveName_util_file[];
extern char data_0210e974[];
extern char data_0210e98c[];
extern char data_0210e994[];
extern char data_0210e99c[];
extern DWCUtilFileWork *sWork_util_file;

void DWCUtilFile_Init(void);
void DWCUtilFile_Shutdown(void);
s32 DWCUtilFile_ArchiveProc(void *p, s32 event);
s32 DWCUtilFile_ReadCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void DWCUtilFile_OnReadDone(s32 p0);
s32 DWCUtilFile_WriteCallback(void);
void *DWCUtilFile_Load(const char *path, u32 *outSize, s32 align);
void DWCUtilFile_Unload(UnkHandle_0208c580 h);
BOOL DWCUtilFile_HasSuffix(const char *a, const char *b, s32 n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_FILE_H */
