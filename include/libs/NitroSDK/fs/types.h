#ifndef LIBS_NITROSDK_FS_TYPES_H
#define LIBS_NITROSDK_FS_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/ResourceManager.h"

typedef struct FSArchive FSArchive;
typedef struct FSDirEntry FSDirEntry;
typedef struct FSDirPos FSDirPos;
typedef struct FSFile FSFile;
typedef struct FSFileID FSFileID;
typedef struct FSFindPathInfo FSFindPathInfo;
typedef struct FSGetPathInfo FSGetPathInfo;
typedef struct FSOpenFileFastInfo FSOpenFileFastInfo;
typedef struct FSROMFATArchiveContext FSROMFATArchiveContext;
typedef struct FSReadDirInfo FSReadDirInfo;
typedef struct W45DirPos W45DirPos;

typedef enum FSCommandType {
    FS_COMMAND_READFILE = 0,
    FS_COMMAND_WRITEFILE = 1,
    FS_COMMAND_SEEKDIR = 2,
    FS_COMMAND_READDIR = 3,
    FS_COMMAND_FINDPATH = 4,
    FS_COMMAND_GETPATH = 5,
    FS_COMMAND_OPENFILEFAST = 6,
    FS_COMMAND_OPENFILEDIRECT = 7,
    FS_COMMAND_CLOSEFILE = 8,
    FS_COMMAND_ACTIVATE = 9,
    FS_COMMAND_IDLE = 10,
    FS_COMMAND_SUSPEND = 11,
    FS_COMMAND_RESUME = 12,
    FS_COMMAND_OPENFILE = 13,
    FS_COMMAND_SEEKFILE = 14,
    FS_COMMAND_GETFILELENGTH = 15,
    FS_COMMAND_GETFILEPOSITION = 16,
    FS_COMMAND_MOUNT = 17,
    FS_COMMAND_UNMOUNT = 18,
    FS_COMMAND_GETARCHIVECAPS = 19,
    FS_COMMAND_CREATEFILE = 20,
    FS_COMMAND_DELETEFILE = 21,
    FS_COMMAND_RENAMEFILE = 22,
    FS_COMMAND_GETPATHINFO = 23,
    FS_COMMAND_SETPATHINFO = 24,
    FS_COMMAND_CREATEDIRECTORY = 25,
    FS_COMMAND_DELETEDIRECTORY = 26,
    FS_COMMAND_RENAMEDIRECTORY = 27,
    FS_COMMAND_GETARCHIVERESOURCE = 28,
    FS_COMMAND_FLUSHFILE = 30,
    FS_COMMAND_SETFILELENGTH = 31,
    FS_COMMAND_OPENDIRECTORY = 32,
    FS_COMMAND_CLOSEDIRECTORY = 33,
    FS_COMMAND_SETSEEKCACHE = 34,
    FS_COMMAND_INVALID = 35
} FSCommandType;

typedef enum FSResult {
    FS_RESULT_SUCCESS = 0,
    FS_RESULT_FAILURE = 1,
    FS_RESULT_BUSY = 2,
    FS_RESULT_CANCELED = 3,
    FS_RESULT_UNSUPPORTED = 4,
    FS_RESULT_ERROR = 5,
    FS_RESULT_PROC_ASYNC = 256,
    FS_RESULT_PROC_DEFAULT = 257,
    FS_RESULT_PROC_UNKNOWN = 258
} FSResult;

struct FSROMFATArchiveContext {
    /* 000 */ u32 base;  /* 00 or an object pointer for custom read functions */
    /* 004 */ u32 fat;  /* offset, or address when the tables are loaded */
    /* 008 */ u32 fat_size;
    /* 00c */ u32 fnt;
    /* 010 */ u32 fnt_size;
    /* 014 */ u32 fat_bak;
    /* 018 */ u32 fnt_bak;
    /* 01c */ void *load_mem;  /* buffer of FS_LoadArchiveTables, 0 = not loaded */
    /* 020 */ FSResult (*read_func)(struct FSArchive *, void *dst, u32 pos, u32 size);
    /* 024 */ FSResult (*write_func)(struct FSArchive *, const void *src, u32 pos, u32 size);
    /* 028 */ u32 unk_28;  /* table_func in the older SDK; not used here */
    /* 02c */ FSResult (*proc)(struct FSFile *, u32 command);
    /* 030 */ u32 proc_flag;  /* bit n = ask proc first for command n */
};

struct FSDirPos {
    /* 000 */ struct FSArchive *arc;
    /* 004 */ u16 own_id;
    /* 006 */ u16 index;
    /* 008 */ u32 pos;
};

struct FSReadDirInfo {
    /* 000 */ FSDirEntry *p_entry;
    /* 004 */ BOOL skip_string;
};

struct FSFindPathInfo {
    /* 000 */ FSDirPos pos;
    /* 00c */ const char *path;
    /* 010 */ BOOL find_directory;
    /* 014 */ void *result;
};

struct FSGetPathInfo {
    /* 000 */ u8 *buf;
    /* 004 */ u32 buf_len;
    /* 008 */ u16 total_len;
    /* 00a */ u16 dir_id;
};

struct FSOpenFileFastInfo {
    /* 000 */ FSFileID id;
};

struct W45DirPos {
    void *arc;
    u16 own_id;
    u16 index;
    u32 pos;
};

#endif /* LIBS_NITROSDK_FS_TYPES_H */
