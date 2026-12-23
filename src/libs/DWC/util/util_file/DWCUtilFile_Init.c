#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0212038c {
    void *f0;           /* 0x00 */
    u8 f4[0x80];        /* 0x04 */
    void *f84;          /* 0x84 */
    u8 f88[0x5c];       /* 0x88 */
    u16 fe4;            /* 0xe4 */
} UnkStruct_0212038c;

typedef struct { u8 b[0x48]; } UnkFile_0208c2ec;
typedef struct { u8 b[0x80]; } UnkBuf_0208c2ec;
typedef struct { u32 ofs; u32 len; } UnkRange_0208c2ec;

extern UnkStruct_0212038c *sWork_util_file;
extern char data_0210e974[];
extern char kArchiveName_util_file[];
extern char data_0210e98c[];

void *DWCUtilHeap_Alloc(u32 size, u32 align);
void FS_InitFile(UnkFile_0208c2ec *f);
BOOL FS_OpenFile(UnkFile_0208c2ec *f, const char *path);
void OS_Terminate(void);
u16 OS_GetLockID(void);
u32 FS_GetFileImageTop(UnkFile_0208c2ec *f);
s32 FS_ReadFile(UnkFile_0208c2ec *f, void *dst, u32 len);
BOOL FS_CloseFile(UnkFile_0208c2ec *f);
void FS_InitArchive(void *p);
BOOL FS_RegisterArchiveName(void *p, const char *s, u32 n);
void FS_SetArchiveProc(void *p, void *fn, u32 v);
BOOL FS_LoadArchive(void *p, u32 size, u32 a0, u32 a1, u32 b0, u32 b1, void *fn1, void *fn2);
u32 FS_LoadArchiveTables(void *p, void *buf, u32 size);
void *DWCUtilStack_CreateFilled(u32 a, void *p, u32 b);
void OS_SPrintf(UnkBuf_0208c2ec *b, const char *s1, const char *s2);
void FS_ChangeDir(UnkBuf_0208c2ec *b);
void DWCUtilFile_ArchiveProc(void);
void DWCUtilFile_ReadCallback(void);
void DWCUtilFile_WriteCallback(void);

void DWCUtilFile_Init(void) {
    UnkFile_0208c2ec file;
    UnkBuf_0208c2ec buf;
    UnkRange_0208c2ec first;
    UnkRange_0208c2ec second;
    u32 size;
    u32 n;

    sWork_util_file = DWCUtilHeap_Alloc(0xe8, 4);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, data_0210e974)) {
        OS_Terminate();
    }
    sWork_util_file->fe4 = OS_GetLockID();
    size = FS_GetFileImageTop(&file);
    FS_ReadFile(&file, &first, 8);
    FS_ReadFile(&file, &second, 8);
    FS_CloseFile(&file);
    FS_InitArchive(sWork_util_file->f88);
    if (!FS_RegisterArchiveName(sWork_util_file->f88, kArchiveName_util_file, 3)) {
        OS_Terminate();
    }
    FS_SetArchiveProc(sWork_util_file->f88, DWCUtilFile_ArchiveProc, 0x602);
    if (!FS_LoadArchive(sWork_util_file->f88, size, second.ofs, second.len, first.ofs, first.len, DWCUtilFile_ReadCallback, DWCUtilFile_WriteCallback)) {
        OS_Terminate();
    }
    n = FS_LoadArchiveTables(sWork_util_file->f88, 0, 0);
    sWork_util_file->f0 = DWCUtilHeap_Alloc(n, 4);
    FS_LoadArchiveTables(sWork_util_file->f88, sWork_util_file->f0, n);
    sWork_util_file->f84 = DWCUtilStack_CreateFilled(0x20, sWork_util_file->f4, 4);
    OS_SPrintf(&buf, data_0210e98c, kArchiveName_util_file);
    FS_ChangeDir(&buf);
}

#pragma thumb reset
