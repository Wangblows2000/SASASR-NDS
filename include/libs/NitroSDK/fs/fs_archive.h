#ifndef LIBS_NITROSDK_FS_FS_ARCHIVE_H
#define LIBS_NITROSDK_FS_FS_ARCHIVE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fs/types.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct FSArchive FSArchive;
typedef struct FSArchiveInterface FSArchiveInterface;
typedef struct FSArchiveResource FSArchiveResource;
typedef struct FSDirPos FSDirPos;
typedef struct FSDirectoryEntryInfo FSDirectoryEntryInfo;
typedef struct FSFile FSFile;
typedef struct FSPathInfo FSPathInfo;
typedef struct FSROMFATArchiveContext FSROMFATArchiveContext;
typedef struct FSiArchiveState FSiArchiveState;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct UnkArc_020cabbc UnkArc_020cabbc;
typedef struct UnkCmd_020ca658 UnkCmd_020ca658;
typedef struct UnkFsCur_0212924c UnkFsCur_0212924c;

struct FSArchive {
    /* 000 */ union { char ptr[4]; const char *longName; } name;  /* ptr[3] == 0: inline name, else pointer into 0212925c */
    /* 004 */ struct FSArchive *next;
    /* 008 */ struct FSFile *list;  /* queued commands, first one runs */
    /* 00c */ OSThreadQueue queue;  /* waits for SUSPENDING to end */
    /* 014 */ u32 flag;
    /* 018 */ u32 lastCommand;  /* last released command that was no event */
    /* 01c */ FSResult lastResult;
    /* 020 */ FSROMFATArchiveContext *userdata;  /* first argument of FS_MountArchive */
    /* 024 */ const FSArchiveInterface *vtbl;
    /* 028 */ FSROMFATArchiveContext context;
};

struct FSArchiveInterface {
    /* 000 */ FSResult (*readFile)(struct FSArchive *, struct FSFile *, void *dst, u32 *length);
    /* 004 */ FSResult (*writeFile)(struct FSArchive *, struct FSFile *, const void *src, u32 *length);
    /* 008 */ FSResult (*seekDirectory)(struct FSArchive *, struct FSFile *, u32 id, u32 position);
    /* 00c */ FSResult (*readDirectory)(struct FSArchive *, struct FSFile *, FSDirectoryEntryInfo *);
    /* 010 */ FSResult (*findPath)(struct FSArchive *, u32 baseid, const char *path, u32 *id, BOOL isDirectory);
    /* 014 */ FSResult (*getPath)(struct FSArchive *, struct FSFile *, BOOL isDirectory, char *buffer, u32 *length);  /* flag not used */
    /* 018 */ FSResult (*openFileFast)(struct FSArchive *, struct FSFile *, u32 id, u32 mode);
    /* 01c */ FSResult (*openFileDirect)(struct FSArchive *, struct FSFile *, u32 top, u32 bottom, u32 *id);
    /* 020 */ FSResult (*closeFile)(struct FSArchive *, struct FSFile *);
    /* 024 */ void (*activate)(struct FSArchive *);
    /* 028 */ void (*idle)(struct FSArchive *);
    /* 02c */ void (*suspend)(struct FSArchive *);
    /* 030 */ void (*resume)(struct FSArchive *);
    /* 034 */ FSResult (*openFile)(struct FSArchive *, struct FSFile *, u32 baseid, const char *path, u32 mode);
    /* 038 */ FSResult (*seekFile)(struct FSArchive *, struct FSFile *, s32 *offset, u32 origin);
    /* 03c */ FSResult (*getFileLength)(struct FSArchive *, struct FSFile *, u32 *length);
    /* 040 */ FSResult (*getFilePosition)(struct FSArchive *, struct FSFile *, u32 *position);
    /* 044 */ void (*mount)(struct FSArchive *);  /* 0 */
    /* 048 */ void (*unmount)(struct FSArchive *);
    /* 04c */ FSResult (*getArchiveCaps)(struct FSArchive *, u32 *caps);
    /* 050 */ void *createFile;  /* 54 58 0 */
    /* 054 */ void *deleteFile;
    /* 058 */ void *renameFile;
    /* 05c */ FSResult (*getPathInfo)(struct FSArchive *, u32 baseid, const char *path, FSPathInfo *);
    /* 060 */ void *setPathInfo;  /* 64 68 6c 0 */
    /* 064 */ void *createDirectory;
    /* 068 */ void *deleteDirectory;
    /* 06c */ void *renameDirectory;
    /* 070 */ FSResult (*getArchiveResource)(struct FSArchive *, FSArchiveResource *);
    /* 074 */ void *unk_74;  /* 78 7c 0 */
    /* 078 */ void *flushFile;
    /* 07c */ void *setFileLength;
    /* 080 */ FSResult (*openDirectory)(struct FSArchive *, struct FSFile *, u32 baseid, const char *path, u32 mode);
    /* 084 */ FSResult (*closeDirectory)(struct FSArchive *, struct FSFile *);
    /* 088 */ FSResult (*setSeekCache)(struct FSArchive *, struct FSFile *, void *buf, u32 size);  /* 0 */
};

struct FSArchiveResource {
    /* 000 */ u64 totalSize;  /* ROM size, header +80 */
    /* 008 */ u64 availableSize;  /* 0 */
    /* 010 */ u32 maxFileHandles;  /* 7fffffff; 10..1f are written as two s64 */
    /* 014 */ u32 currentFileHandles;  /* 0 */
    /* 018 */ u32 maxDirectoryHandles;  /* 7fffffff */
    /* 01c */ u32 currentDirectoryHandles;  /* 0 */
    /* 020 */ u32 unk_20[4];  /* 0; probably sector and cluster counts */
};

struct FSiArchiveState {
    /* 000 */ FSArchive *arc_list;
    /* 004 */ FSDirPos current_dir_pos;
};

typedef FSResult (*FS_ARCHIVE_READ_FUNC)(FSArchive *arc, void *dst, u32 src, u32 len);

typedef FSResult (*FS_ARCHIVE_WRITE_FUNC)(FSArchive *arc, const void *src, u32 dst, u32 len);

typedef FSResult (*FS_ARCHIVE_PROC_FUNC)(struct FSFile *file, FSCommandType cmd);

struct UnkArc_020cabbc {
    u32 name;                       /* 0x00 */
    struct UnkArc_020cabbc *next;   /* 0x04 */
    struct UnkCmd_020ca658 *cmds;   /* 0x08 */
    u8 pad0c[0x14 - 0x0c];
    u32 flags;                      /* 0x14 */
    u8 pad18[0x24 - 0x18];
    u32 *table;                     /* 0x24 */
};

/* current-directory / archive-list globals at sArchiveState_fs_archive */
struct UnkFsCur_0212924c {
    UnkArc_020cabbc *list; /* 0x00 */
    UnkArc_020cabbc *arc;  /* 0x04 */
    u16 dirId;             /* 0x08 */
    u16 pad0a;             /* 0x0a */
    u32 pos;               /* 0x0c */
};

#ifdef __cplusplus
extern "C" {
#endif

extern const char data_02113a64[];
extern UnkFsCur_0212924c sArchiveState_fs_archive;
extern char sLongArchiveNames_fs_archive[16][16];
extern char sCurrentDirPath_fs_archive[];

FSFile *FSi_NextCommand(FSArchive *a, BOOL wait);
void FSi_ExecuteAsyncCommand(FSFile *p);
void FSi_ExecuteSyncCommand(FSFile *p);
BOOL FSi_SendCommand(FSFile *f, u32 cmd, BOOL sync);
FSArchive *FS_FindArchive(const char *name, const char *s);
BOOL FS_SetCurrentDirectory(const char *path);
int FSi_CopyPathPart(char *dst, int n, const char *src, int max, BOOL *over);
FSArchive *FS_NormalizePath(const char *path, u32 *id, char *buf);
void FS_InitArchive(u8 *p0);
BOOL FS_RegisterArchiveName(UnkArc_020cabbc *arc, const char *name, u32 len);
void FS_ReleaseArchiveName(UnkArc_020cabbc *arc);
s32 FS_GetArchiveName(s32 p0);
BOOL FS_MountArchive(FSArchive *arc, u32 base, u32 *table);
BOOL FS_UnmountArchive(FSArchive *arc);
BOOL FS_SuspendArchive(FSArchive *arc);
BOOL FS_ResumeArchive(FSArchive *arc);
void FS_NotifyArchiveAsyncEnd(FSArchive *arc, s32 res);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_ARCHIVE_H */
