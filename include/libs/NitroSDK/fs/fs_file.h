#ifndef LIBS_NITROSDK_FS_FS_FILE_H
#define LIBS_NITROSDK_FS_FS_FILE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Resource/File.h"
#include "libs/NitroSDK/fs/types.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct FSArchive FSArchive;
typedef struct FSArgOpenFileDirect FSArgOpenFileDirect;
typedef struct FSArgReadFile FSArgReadFile;
typedef struct FSDirPos FSDirPos;
typedef struct FSFile FSFile;
typedef struct FSFindPathInfo FSFindPathInfo;
typedef struct FSGetPathInfo FSGetPathInfo;
typedef struct FSOpenFileDirectInfo FSOpenFileDirectInfo;
typedef struct FSOpenFileFastInfo FSOpenFileFastInfo;
typedef struct FSReadDirInfo FSReadDirInfo;
typedef struct FSReadFileInfo FSReadFileInfo;
typedef struct FSSeekDirInfo FSSeekDirInfo;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct SpeechQueueEntry SpeechQueueEntry;
typedef struct UnkStruct_020cb280 UnkStruct_020cb280;
typedef struct UnkStruct_020cb558 UnkStruct_020cb558;
typedef struct UnkStruct_020cb5b4 UnkStruct_020cb5b4;

struct FSArgOpenFileDirect {
    /* 000 */ u32 id;
    /* 004 */ u32 top;
    /* 008 */ u32 bottom;
    /* 00c */ u32 mode;
};

struct FSArgReadFile {
    /* 000 */ void *buffer;
    /* 004 */ u32 length;
};

struct FSSeekDirInfo {
    /* 000 */ FSDirPos pos;
};

struct FSOpenFileDirectInfo {
    /* 000 */ u32 top;
    /* 004 */ u32 bottom;
    /* 008 */ u32 index;
};

struct FSReadFileInfo {
    /* 000 */ void *dst;
    /* 004 */ u32 len_org;
    /* 008 */ u32 len;
};

struct FSFile {
    /* 000 */ struct FSFile *next;  /* archive command list */
    /* 004 */ void *userdata;  /* &prop while open, 0 when closed */
    /* 008 */ FSArchive *arc;
    /* 00c */ u32 stat;
    /* 010 */ void *argument;  /* FSArg* of the running command */
    /* 014 */ FSResult error;
    /* 018 */ OSThreadQueue queue;
    /* 020 */ union { struct { u32 own_id; u32 top; u32 bottom; u32 pos; } file; struct { FSDirPos pos; u32 parent; } dir; } prop;
    /* 030 */ union { FSSeekDirInfo seekdir; FSReadDirInfo readdir; FSFindPathInfo findpath; FSGetPathInfo getpath; FSOpenFileFastInfo openfilefast; FSOpenFileDirectInfo openfiledirect; FSReadFileInfo readfile; FSArgReadFile asyncRead; } arg;
};

struct UnkStruct_020cb280 { u32 a0, a4, a8, ac, b0, b4, b8, bc; };

struct UnkStruct_020cb558 {
    void *arc;
    u16 own_id;
    u16 index;
    u32 pos;
};

struct UnkStruct_020cb5b4 {
    void *arc;      /* 0x00 */
    union {
        u32 file_id;
        struct { u16 own_id; u16 index; } d;
    } u;            /* 0x04 */
    u32 pos;        /* 0x08 */
    u32 is_dir;     /* 0x0c */
    u32 name_len;   /* 0x10 */
    char name[0x80];/* 0x14 */
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL FS_WaitAsync(FSFile *p);
int FSi_DecrementSjisPosition(const char *s, int len);
int FSi_IncrementSjisPositionToSlash(const char *s, int i);
s32 FSi_DecrementSjisPositionToSlash(const u8 *s, s32 pos);
int FSi_TrimSjisTrailingSlash(char *path);
void FS_InitFile(UnkStruct_020cb280 *o);
void FS_CancelFile(u8 *p0);
BOOL FS_ConvertPathToFileID(SpeechQueueEntry *out, const char *path);
BOOL FS_OpenFileDirect(FSFile *f, void *arc, u32 b, u32 c, u32 a);
BOOL FS_OpenFileFast(FSFile *f, SpeechQueueEntry id);
BOOL FS_OpenFileEx(FSFile *f, const char *path, u32 mode);
void FS_CloseFile(s32 p0);
void FS_SetSeekCache(FSFile *o, u32 a, u32 b);
u32 FS_GetFileLength(FSFile *f);
u32 FS_GetFilePosition(FSFile *f);
void FS_SeekFile(FSFile *o, u32 a, u32 b);
s32 FS_ReadFile(FSFile *f, void *buf, s32 len);
s32 FS_ReadFileAsync(FSFile *f, void *buf, s32 len);
BOOL FS_OpenDirectory(FSFile *f, const char *path, u32 mode);
BOOL FS_ReadDirectory(FSFile *f, u8 *entry);
BOOL FS_SeekDir(FSFile *f, const UnkStruct_020cb558 *pos);
void FS_RewindDir(FSFile *o);
void FSi_ConvertDirectoryEntry(UnkStruct_020cb5b4 *o, void *arc, u8 *e);
void FS_OpenFile(s32 p0, s32 p1);
void FS_GetLength(void);
void FS_FindDir(s32 p0, s32 p1);
BOOL FS_ReadDir(FSFile *f, void *o);
void FS_ChangeDir(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_FS_FS_FILE_H */
