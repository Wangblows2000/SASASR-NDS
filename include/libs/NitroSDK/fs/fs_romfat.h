#ifndef LIBS_NITROSDK_FS_FS_ROMFAT_H
#define LIBS_NITROSDK_FS_FS_ROMFAT_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ResourceManager.h"
#include "libs/NitroSDK/card/card_rom.h"
#include "libs/NitroSDK/fs/types.h"

typedef struct CARDPulledOutState CARDPulledOutState;
typedef struct FSArchive FSArchive;
typedef struct FSArchiveFAT FSArchiveFAT;
typedef struct FSArchiveFNT FSArchiveFNT;
typedef struct FSArgFindPath FSArgFindPath;
typedef struct FSArgGetPath FSArgGetPath;
typedef struct FSArgOpenFile FSArgOpenFile;
typedef struct FSArgOpenFileFast FSArgOpenFileFast;
typedef struct FSArgReadDirectory FSArgReadDirectory;
typedef struct FSArgSeekDirectory FSArgSeekDirectory;
typedef struct FSArgSeekFile FSArgSeekFile;
typedef struct FSArgSetSeekCache FSArgSetSeekCache;
typedef struct FSDateTime FSDateTime;
typedef struct FSDirEntry FSDirEntry;
typedef struct FSDirPos FSDirPos;
typedef struct FSDirectoryEntryInfo FSDirectoryEntryInfo;
typedef struct FSFile FSFile;
typedef struct FSFileID FSFileID;
typedef struct FSGetPathInfo FSGetPathInfo;
typedef struct FSPathInfo FSPathInfo;
typedef struct FSiOverlayState FSiOverlayState;
typedef struct FSiSyncReadParam FSiSyncReadParam;
typedef struct UnkArc_020cbe38 UnkArc_020cbe38;
typedef struct UnkCmd_020cb8d8 UnkCmd_020cb8d8;
typedef struct UnkCmd_020cba40 UnkCmd_020cba40;
typedef struct UnkEntry_020cb8d8 UnkEntry_020cb8d8;
typedef struct UnkEntry_020cba40 UnkEntry_020cba40;
typedef struct UnkFat_020cbe38 UnkFat_020cbe38;
typedef struct UnkId_020cb8d8 UnkId_020cb8d8;
typedef struct UnkId_020cba40 UnkId_020cba40;
typedef struct UnkPos_020cba40 UnkPos_020cba40;
typedef struct UnkStruct_020cc230 UnkStruct_020cc230;
typedef struct W45DirPos W45DirPos;
typedef struct W45File_FSi_RomFatSeekFile W45File_FSi_RomFatSeekFile;

typedef enum CARDResult {
    CARD_RESULT_SUCCESS = 0,
    CARD_RESULT_FAILURE = 1,
    CARD_RESULT_INVALID_PARAM = 2,
    CARD_RESULT_UNSUPPORTED = 3,
    CARD_RESULT_TIMEOUT = 4,
    CARD_RESULT_ERROR = 5,
    CARD_RESULT_NO_RESPONSE = 6,
    CARD_RESULT_CANCELED = 7
} CARDResult;

typedef enum CARDTargetMode {
    CARD_TARGET_NONE = 0,
    CARD_TARGET_ROM = 1,
    CARD_TARGET_BACKUP = 2
} CARDTargetMode;

typedef enum CARDRequest {
    CARD_REQ_INIT = 0,
    CARD_REQ_ACK = 1,
    CARD_REQ_IDENTIFY = 2,
    CARD_REQ_READ_ID = 3,
    CARD_REQ_READ_ROM = 4,
    CARD_REQ_WRITE_ROM = 5,
    CARD_REQ_READ_BACKUP = 6,
    CARD_REQ_WRITE_BACKUP = 7,
    CARD_REQ_PROGRAM_BACKUP = 8,
    CARD_REQ_VERIFY_BACKUP = 9,
    CARD_REQ_ERASE_PAGE_BACKUP = 10,
    CARD_REQ_ERASE_SECTOR_BACKUP = 11,
    CARD_REQ_ERASE_CHIP_BACKUP = 12,
    CARD_REQ_READ_STATUS = 13,
    CARD_REQ_WRITE_STATUS = 14,
    CARD_REQ_ERASE_SUBSECTOR_BACKUP = 15
} CARDRequest;

typedef enum CARDRequestMode {
    CARD_REQUEST_MODE_RECV = 0,
    CARD_REQUEST_MODE_SEND = 1,
    CARD_REQUEST_MODE_SEND_VERIFY = 2,
    CARD_REQUEST_MODE_SPECIAL = 3
} CARDRequestMode;

typedef enum CARDStatFlag {
    CARD_STAT_INIT = 1,
    CARD_STAT_INIT_CMD = 2,
    CARD_STAT_BUSY = 4,
    CARD_STAT_TASK = 8,
    CARD_STAT_REQ = 32,
    CARD_STAT_CANCEL = 64
} CARDStatFlag;

typedef enum CARDAccessLevel {
    CARD_ACCESS_LEVEL_BACKUP_R = 1,
    CARD_ACCESS_LEVEL_BACKUP_W = 2,
    CARD_ACCESS_LEVEL_ROM = 4
} CARDAccessLevel;

typedef enum CARDEvent {
    CARD_EVENT_PULLEDOUT = 1,
    CARD_EVENT_SLOTRESET = 2
} CARDEvent;

typedef enum CARDPxiCommand {
    CARD_PXI_COMMAND_TERMINATE = 1,
    CARD_PXI_COMMAND_RESET_SLOT = 2,
    CARD_PXI_COMMAND_PULLED_OUT = 17
} CARDPxiCommand;

typedef enum FSSeekFileMode {
    FS_SEEK_SET = 0,
    FS_SEEK_CUR = 1,
    FS_SEEK_END = 2
} FSSeekFileMode;

struct CARDPulledOutState {
    /* 000 */ s32 slotResetCount;
    /* 004 */ BOOL isPulledOut;
    /* 008 */ BOOL (*userCallback)(void);  /* returns TRUE = terminate now */
};

struct FSArchiveFAT {
    /* 000 */ u32 top;
    /* 004 */ u32 bottom;
};

struct FSArchiveFNT {
    /* 000 */ u32 start;
    /* 004 */ u16 index;
    /* 006 */ u16 parent;
};

struct FSArgFindPath {
    /* 000 */ u32 baseid;
    /* 004 */ const char *path;
    /* 008 */ u32 id;
    /* 00c */ BOOL isDirectory;
};

struct FSArgGetPath {
    /* 000 */ BOOL isDirectory;
    /* 004 */ char *buffer;
    /* 008 */ u32 length;
};

struct FSArgOpenFile {
    /* 000 */ u32 baseid;
    /* 004 */ const char *path;
    /* 008 */ u32 mode;
};

struct FSArgOpenFileFast {
    /* 000 */ u32 id;
    /* 004 */ u32 mode;
};

struct FSArgReadDirectory {
    /* 000 */ FSDirectoryEntryInfo *info;
};

struct FSArgSeekDirectory {
    /* 000 */ u32 id;
    /* 004 */ u32 position;
};

struct FSArgSeekFile {
    /* 000 */ s32 offset;
    /* 004 */ u32 origin;
};

struct FSArgSetSeekCache {
    /* 000 */ void *buffer;
    /* 004 */ u32 size;
};

struct FSDirEntry {
    /* 000 */ union { FSFileID file_id; FSDirPos dir_id; } u;
    /* 00c */ BOOL is_directory;
    /* 010 */ u32 name_len;
    /* 014 */ char name [128];
};

struct FSDirectoryEntryInfo {
    /* 000 */ char shortname [16];  /* first 4 bytes cleared by 020cb520 (sizeof of the pointer) */
    /* 010 */ u32 shortname_length;  /* 0 */
    /* 014 */ char longname [0x104];
    /* 118 */ u32 longname_length;
    /* 11c */ u32 attributes;
    /* 120 */ FSDateTime unk_120;  /* access, change and creation time in some order; only 138 is written */
    /* 138 */ FSDateTime unk_138;
    /* 150 */ FSDateTime unk_150;
    /* 168 */ u32 filesize;
    /* 16c */ u32 id;  /* file id, or directory own_id | index << 16; -1 = none */
};

struct FSPathInfo {
    /* 000 */ u32 attributes;
    /* 004 */ FSDateTime times[3];  /* cleared */
    /* 04c */ u32 filesize;
    /* 050 */ u32 id;
};

struct FSiOverlayState {
    /* 000 */ FSArchive *romArchive;
    /* 004 */ struct { u32 offset; u32 length; } ovt9;  /* offset -1 after multiboot start */
    /* 00c */ struct { u32 offset; u32 length; } ovt7;
    /* 014 */ const void *digestKey;
    /* 018 */ u32 digestKeyLength;  /* 40h */
};

struct FSiSyncReadParam {
    /* 000 */ FSArchive *arc;
    /* 004 */ u32 pos;
};

struct UnkId_020cb8d8 {
    u32 arc;
    u32 id;
};

struct UnkEntry_020cb8d8 {
    union {
        FSDirPos dir;
        UnkId_020cb8d8 file;
    } u;               /* 0x00 */
    u32 isDir;         /* 0x0c */
    u32 nameLen;       /* 0x10 */
    char name[128];    /* 0x14 */
};

struct UnkCmd_020cb8d8 {
    u8 pad0[0x20];
    FSDirPos cur;   /* 0x20 */
    u32 parent;            /* 0x2c */
    union {
        FSDirPos pos;
        struct {
            UnkEntry_020cb8d8 *entry;
            u32 skip;
        } rd;
    } arg;                 /* 0x30 */
    const char *path;      /* 0x3c */
    BOOL wantDir;          /* 0x40 */
    void *out;             /* 0x44 */
};

struct UnkPos_020cba40 {
    u32 arc;     /* 0x0 */
    u16 ownId;   /* 0x4 */
    u16 index;   /* 0x6 */
    u32 pos;     /* 0x8 */
};

struct UnkId_020cba40 {
    u32 arc;
    u32 id;
};

struct UnkEntry_020cba40 {
    union {
        UnkPos_020cba40 dir;
        UnkId_020cba40 file;
    } u;               /* 0x00 */
    u32 isDir;         /* 0x0c */
    u32 nameLen;       /* 0x10 */
    char name[128];    /* 0x14 */
};

struct UnkCmd_020cba40 {
    u8 pad0[8];
    void *arc;             /* 0x08 */
    u32 flags;             /* 0x0c */
    u8 pad10[0x10];
    union {
        UnkPos_020cba40 dir;
        u32 fileId;
    } cur;                 /* 0x20 */
    u32 parent;            /* 0x2c */
    union {
        FSGetPathInfo path;
        struct {
            UnkEntry_020cba40 *entry;
            u32 skip;
        } rd;
    } arg;                 /* 0x30 */
    u8 pad3c[0x48 - 0x3c];
};

struct UnkStruct_020cc230 {
    u32 unk0;
    u32 unk4;
    s64 unk8;
    s64 unk10;
    s64 unk18;
    s64 unk20;
    s64 unk28;
};

struct UnkFat_020cbe38 {
    u32 f0;
    u32 fatOfs;  /* 0x4 */
    u32 fatSize; /* 0x8 */
};

struct UnkArc_020cbe38 {
    u8 pad0[0x20];
    UnkFat_020cbe38 *fat; /* 0x20 */
};

struct W45File_FSi_RomFatSeekFile {
    struct W45File_FSi_RomFatSeekFile *next;   /* 0x00 */
    void *unk04;            /* 0x04 */
    void *arc;              /* 0x08 */
    u32 stat;               /* 0x0c */
    void *arg;              /* 0x10 */
    s32 error;              /* 0x14 */
    u8 unk18[8];            /* 0x18 */
    W45DirPos dir;          /* 0x20 */
    u32 parent;             /* 0x2c */
    u32 prop[6];            /* 0x30 */
};

typedef s32 (*W45Cmd)(FSFile *f);

#ifdef __cplusplus
extern "C" {
#endif

extern W45Cmd fsi_default_command[];
extern u8 sRomFatInterface_fs_romfat[];
extern const char data_02113a6c[];

s32 FSi_ReadTable(u8 *p0, s32 p1, s32 p2);
void FSi_SeekDirDirect(u8 *p0, s32 p1);
s32 FSi_SeekDirCommand(FSFile *f);
s32 FSi_ReadDirCommand(FSFile *f);
int FSi_FindPathCommand(UnkCmd_020cb8d8 *c);
int FSi_GetPathCommand(UnkCmd_020cba40 *o);
s32 FSi_OpenFileFastCommand(FSFile *f);
s32 FSi_OpenFileDirectCommand(u8 *p0);
s32 FSi_ReadFileCommand(FSFile *f);
s32 FSi_WriteFileCommand(FSFile *f);
s32 FSi_CloseFileCommand(void);
s32 FSi_TranslateCommand(FSFile *f, u32 cmd, BOOL block);
void FSi_RomFatReadFile(s32 p0, u8 *p1, s32 p2, u8 *p3);
void FSi_RomFatWriteFile(s32 p0, u8 *p1, s32 p2, u8 *p3);
s32 FSi_RomFatSeekDirectory(void *arc, FSFile *f, u32 id, u32 pos);
int FSi_RomFatReadDirectory(UnkArc_020cbe38 *arc, FSFile *c, FSDirectoryEntryInfo *out);
s32 FSi_RomFatFindPath(void *arc, u16 dir_id, const char *path, u32 *out, BOOL is_dir);
s32 FSi_RomFatGetPath(void *arc, FSFile *f, u32 unused, void *buf, u32 *len);
s32 FSi_RomFatOpenFileFast(void *a, FSFile *o, void *b);
s32 FSi_RomFatOpenFileDirect(void *arc, FSFile *f, u32 top, u32 bottom, u32 *id);
s32 FSi_RomFatCloseFile(s32 p0, u8 *p1);
void FSi_RomFatActivate(void *arg);
void FSi_RomFatIdle(void *arg);
void FSi_RomFatSuspend(void *arg);
void FSi_RomFatResume(void *arg);
s32 FSi_RomFatOpenFile(void *arc, FSFile *f, u16 dir_id, const char *path, u32 x);
s32 FSi_RomFatSeekFile(void *arc, W45File_FSi_RomFatSeekFile *f, s32 *pos, u32 mode);
s32 FSi_RomFatGetFileLength(s32 p0, u8 *p1, u8 *p2);
s32 FSi_RomFatGetFilePosition(s32 p0, u8 *p1, u8 *p2);
void FSi_RomFatUnmount(u8 *p0);
void FSi_RomFatGetArchiveCaps(s32 p0, u8 *p1);
s32 FSi_RomFatOpenDirectory(void *arc, FSFile *f, u16 dir_id, const char *path);
s32 FSi_RomFatCloseDirectory(s32 p0, u8 *p1);
s32 FSi_RomFatGetPathInfo(void *arc, u32 dir_id, const char *path, FSPathInfo *o);
s32 FSi_RomFatGetArchiveResource(void *p, UnkStruct_020cc230 *o);
s32 FSi_ReadMemCallback(s32 p0, s32 p1, s32 p2, s32 p3);
s32 FSi_WriteMemCallback(s32 p0, s32 p1, s32 p2, s32 p3);
void FS_LoadArchive(u8 *arc, u32 base, u32 fat, u32 fat_size, u32 fnt, u32 fnt_size, void *read, void *write);
void FS_UnloadArchive(void);
s32 FSi_GetRomFatFileLength(u8 *p0, s32 p1);
s32 FSi_GetRomFatFilePosition(u8 *p0, s32 p1);
void FS_SetArchiveProc(FSArchive *o, s32 a, s32 b);
u32 FS_LoadArchiveTables(FSArchive *arc, void *buf, u32 size);
u32 FS_UnloadArchiveTables(FSArchive *arc);
s32 FS_GetArchiveBase(u8 *p0);
s32 FS_GetArchiveOffset(u8 *p0, s32 p1);
s32 FS_IsArchiveTableLoaded(u8 *p0);
s32 FS_GetFileImageTop(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_ROMFAT_H */
